#include <nitro/os_time.h>

#include "../game/dwc_match.h"

/* A buddy's status, GpBuddyStatus of dwc_session.h; that header cannot stand beside dwc_match.h. */
typedef struct {
    int profileId;
    int status;
    char statusText[0x100];
    char location[0x100];
    unsigned int address;
    int port;
} BuddyStatus;
#define PRESENCE_SEARCHING_FRIENDS 4

extern void *DwcLogin_GetUserData(void);
struct DwcRecord; /* game/dwc_session.h; the same record as FriendKey */
extern int DWC_GetGsProfileId(DwcUserData *userData, struct DwcRecord *friendRecord);
extern int Dwc_CheckFriendRecord(const void *friendData);
struct GpConnection;
extern int Gp_GetBuddyIndex(struct GpConnection **connection, int profileId, int *index);
struct GpConnection;
extern int Gp_GetBuddyStatus(struct GpConnection **connection, int index, BuddyStatus *out);
extern int Dwc_ReadDelimitedValue(char *key, char *value, char *text, int separator);
extern unsigned int strtoul(const char *text, char **end, int base);
extern int DwcMatch_RequestMatch(int profileId, int sendLater);
extern unsigned int gDwcStatusVersionKey[1]; /* one word with the text "VER" */
extern char gDwcMatchMaxMembersKey[]; /* "FME": must equal maxMembers */
extern char gDwcStatusMdfKey[]; /* "MDF": only has to be there */

/* Asks the next listed friend who searches too, with the same version and number of players, for a
 * match. `stayOnCurrent`: begins with the friend at friendCursor, not with the one after. A request
 * to `lastProfileId` is sent later. When no friend fits, starts the wait of 3 seconds and returns
 * 0. */
int DwcMatch_RequestNextFriendMatch(int sendLater, int stayOnCurrent, int lastProfileId) {
    int profileId;
    int start;
    int skipFirst;
    int isLooped;
    int i;
    int result;
    char mdf[2];
    char fme[6];
    int buddyIndex;
    char version[12];
    BuddyStatus status;
    DwcMatchWork *work;
    DwcMatchWork *listWork;
    DwcMatchWork *indexWork;
    DwcMatchWork *cursorWork;
    void *userData;
    int mdfLength;

    if (stayOnCurrent != 0) {
        start = DWC_MATCH->friendCursor;
    } else if (DWC_MATCH->friendCursor >= DWC_MATCH->listedFriendCount - 1) {
        start = 0;
    } else {
        start = DWC_MATCH->friendCursor + 1;
    }
    isLooped = 0;
    skipFirst = (stayOnCurrent == 0);
    for (;;) {
        if (skipFirst != 0 || isLooped != 0) {
            DWC_MATCH->friendCursor++;
            if (DWC_MATCH->friendCursor >= DWC_MATCH->listedFriendCount) {
                DWC_MATCH->friendCursor = 0;
            }
        }
        if (isLooped != 0 && start == DWC_MATCH->friendCursor) {
            DWC_MATCH->replyTimeout = 3000;
            work = DWC_MATCH;
            work->replyTick = OS_GetTick();
            DWC_MATCH->reserveDeferred = 0;
            return 0;
        }
        isLooped = 1;
        /* Pointers of their own: the original gets the work area three times, in this order. */
        userData = DwcLogin_GetUserData();
        listWork = DWC_MATCH;
        indexWork = DWC_MATCH;
        cursorWork = DWC_MATCH;
        profileId = DWC_GetGsProfileId(
            userData,
            (struct DwcRecord *)
                &listWork->friendList[indexWork->listedFriends[cursorWork->friendCursor]]);
        if (profileId == 0 || profileId == -1) {
            continue;
        }
        if (Dwc_CheckFriendRecord(
                &DWC_MATCH->friendList[DWC_MATCH->listedFriends[DWC_MATCH->friendCursor]]) == 0) {
            continue;
        }
        for (i = 1; i <= DWC_MATCH->peerCount; i++) {
            if (profileId == DWC_MATCH->profileIds[i]) {
                break;
            }
        }
        if (i <= DWC_MATCH->peerCount) {
            continue;
        }
        result = Gp_GetBuddyIndex(DWC_MATCH->gpConnection, profileId, &buddyIndex);
        if ((result | Gp_GetBuddyStatus(DWC_MATCH->gpConnection, buddyIndex, &status)) != 0) {
            continue;
        }
        if (status.status != PRESENCE_SEARCHING_FRIENDS) {
            continue;
        }
        i = Dwc_ReadDelimitedValue((char *)gDwcStatusVersionKey, version, status.statusText, '/');
        result = Dwc_ReadDelimitedValue(gDwcMatchMaxMembersKey, fme, status.statusText, '/');
        mdfLength = Dwc_ReadDelimitedValue(gDwcStatusMdfKey, mdf, status.statusText, '/');
        if (i <= 0 || result <= 0 || mdfLength <= 0) {
            continue;
        }
        if (strtoul(version, 0, 10) != DWC_MATCH_VERSION) {
            continue;
        }
        if (strtoul(fme, 0, 10) != DWC_MATCH->maxMembers) {
            continue;
        }
        if (profileId == lastProfileId) {
            sendLater = 1;
        }
        return DwcMatch_RequestMatch(profileId, sendLater);
    }
}
