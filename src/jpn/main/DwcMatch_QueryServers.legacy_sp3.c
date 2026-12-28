#include <nitro/os_format.h>

#include "../game/dwc_match.h"

extern int DwcMatch_FormatSearchFilter(char *buffer, int profileId, int players, int type);
extern void GsBrowser_ClearServers(struct GsBrowser *browser);
extern int GsBrowser_RequestServerListWithFlag80(struct GsBrowser *browser, int async,
                                                 int disconnectOnComplete, unsigned char *keys,
                                                 int numKeys, const char *filter, int maxServers);
extern char gDwcMatchPidKey[]; /* "dwc_pid" */
extern char gDwcMatchFilterFormat[]; /* "%s and (%s)" */
extern char gDwcMatchPidFilterFormat[]; /* "%s = %u" */
extern DwcMatchKey gDwcMatchKeys[];

/* The standard keys asked for. */
enum { KEY_NUM_PLAYERS = 8, KEY_MAX_PLAYERS = 10 };
#define FIXED_KEY_COUNT 7

/* Asks the server list for hosts: the keys wanted, a filter for the state of the matching, and the
 * request itself. A search looks for strangers, or for the host to move to; the other states look
 * for `profileId`. Returns 0, or the error of the request. */
int DwcMatch_QueryServers(int profileId) {
    char filter[0x100];
    unsigned char keys[FIXED_KEY_COUNT + DWC_KEY_COUNT];
    int keyCount;
    int i;
    char *extraFilter;
    int result;
    DwcMatchKey *key;
    unsigned char *out;

    keys[0] = KEY_NUM_PLAYERS;
    keys[1] = KEY_MAX_PLAYERS;
    keys[2] = DWC_KEY_PID;
    keys[3] = DWC_KEY_MTYPE;
    keys[4] = DWC_KEY_MRESV;
    keys[5] = DWC_KEY_MVER;
    keys[6] = DWC_KEY_EVAL;
    keyCount = FIXED_KEY_COUNT;
    if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY || DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
        out = keys + FIXED_KEY_COUNT;
        key = gDwcMatchKeys;
        for (i = 0; i < DWC_KEY_COUNT; i++) {
            if (key->id != 0) {
                *out++ = key->id;
                keyCount++;
            }
            key++;
        }
    }
    switch (DWC_MATCH->state) {
    case DWC_STATE_SEARCH:
        if (DWC_MATCH->moveProfileId == 0) {
            /* volatile: the original loads each value right after its call of DwcMatch_GetWork. */
            DwcMatch_FormatSearchFilter(filter, *(volatile int *)&DWC_MATCH->ownProfileId,
                                        *(volatile unsigned char *)&DWC_MATCH->maxMembers,
                                        *(volatile unsigned char *)&DWC_MATCH->matchType);
            extraFilter = gDwcMatchExtraFilter;
            if (extraFilter != 0) {
                OS_SNPrintf(filter, sizeof(filter), gDwcMatchFilterFormat, filter, extraFilter);
            }
            break;
        }
        profileId = DWC_MATCH->moveProfileId;
        /* fall through */
    case DWC_STATE_WAIT_LISTED:
    case DWC_STATE_RESERVE:
    case DWC_STATE_QUERY_PEER:
        OS_SNPrintf(filter, sizeof(filter), gDwcMatchPidFilterFormat, gDwcMatchPidKey, profileId);
        DWC_MATCH->requestProfileId = profileId;
        break;
    }
    GsBrowser_ClearServers(DWC_MATCH->browser);
    for (i = 0; i < 5; i++) {
        result = GsBrowser_RequestServerListWithFlag80(DWC_MATCH->browser, 1, 0, keys, keyCount,
                                                       filter, 6);
        if (result == 0) {
            return result;
        }
        if (result != 2) {      /* 2: the host name is not found; tries again */
            return result;
        }
    }
    return result;
}
