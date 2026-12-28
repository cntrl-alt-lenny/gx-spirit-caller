#include "../game/dwc_match.h"

struct GsServer;
extern int GsBrowser_GetServerCount(struct GsBrowser *browser);
extern struct GsServer *GsBrowser_GetServer(struct GsBrowser *browser, int index);
extern int GsServer_GetIntField(struct GsServer *server, const unsigned char *name, int fallback);
extern void GsBrowser_RemoveServer(struct GsBrowser *browser, struct GsServer *server);
extern void GsServer_SetIntField(void *server, void *name, int value);
extern void GsBrowser_SortServers(struct GsBrowser *browser, int ascending, char *sortKey,
                                  int mode);
extern u32 Dwc_GetRandomValue(u32 limit);
extern char gDwcMatchEvalKeyName[]; /* "dwc_eval", the rating */
extern unsigned char gDwcMatchPidKey[]; /* "dwc_pid" */

#define MAX_RATING 0x7fffff

/* Takes the servers out of the list that are peers already (in a match with strangers) or that the
 * game rejects, and rates the others: the game's rating, with a random low byte. With `isSorted`
 * the best comes first. Returns 0 if the game has rejected servers and none is left, else 1. */
int DwcMatch_FilterServers(int isSorted) {
    int isPeer;
    int profileId;
    int hasRejected = 0;
    int i = 0;
    int k;
    struct GsServer *server;

    for (; i < GsBrowser_GetServerCount(DWC_MATCH->browser); i++) {
        server = GsBrowser_GetServer(DWC_MATCH->browser, i);
        if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
            profileId = GsServer_GetIntField(server, gDwcMatchPidKey, 0);
            isPeer = 0;
            for (k = 1; k <= DWC_MATCH->peerCount; k++) {
                if (profileId == DWC_MATCH->profileIds[k]) {
                    GsBrowser_RemoveServer(DWC_MATCH->browser, server);
                    isPeer = 1;
                    i--;
                    break;
                }
            }
            if (isPeer) {
                continue;
            }
        }
        if (DWC_MATCH->evaluateCallback != 0) {
            DwcMatchWork *work = DWC_MATCH;
            int rating = work->evaluateCallback(i, DWC_MATCH->evaluateArg);

            if (rating > 0) {
                if (rating > MAX_RATING) {
                    rating = MAX_RATING;
                }
                GsServer_SetIntField(server, gDwcMatchEvalKeyName,
                                     Dwc_GetRandomValue(0x100) | (rating << 8));
            } else {
                GsBrowser_RemoveServer(DWC_MATCH->browser, server);
                hasRejected = 1;
                i--;
            }
        } else {
            GsServer_SetIntField(server, gDwcMatchEvalKeyName, Dwc_GetRandomValue(0x80));
        }
    }
    if (isSorted != 0 && GsBrowser_GetServerCount(DWC_MATCH->browser) != 0) {
        GsBrowser_SortServers(DWC_MATCH->browser, 0, gDwcMatchEvalKeyName, 0);
    }
    if (hasRejected != 0 && GsBrowser_GetServerCount(DWC_MATCH->browser) == 0) {
        return 0;
    }
    return 1;
}
