#include "game/network_text.h"

#include <nitro/os_time.h>

#include "game/dwc_match.h"

struct GsServer;
extern struct GsServer *GsBrowser_GetServer(struct GsBrowser *browser, int index);
extern int GsServer_GetIntField(struct GsServer *server, const unsigned char *name, int fallback);
extern int GsServer_GetAddress(void *server);
extern unsigned short GsServer_GetPort(struct GsServer *server);

/* Sends a reservation to `profileId` (for strangers: to the first server of the list). With
 * `sendLater`, or while this console's public address is unknown, only notes it for later. */
int DwcMatch_RequestMatch(int profileId, int sendLater) {
    int values[3];
    int count;
    unsigned char command;
    void *server;
    DwcMatchWork *work;

    if (sendLater != 0 || (DWC_MATCH->publicAddress == 0 && DWC_MATCH->publicPort == 0)) {
        DWC_MATCH->reserveDeferred = 1;
        work = DWC_MATCH;
        work->deferTick = OS_GetTick();
        DWC_MATCH->profileIds[0] = profileId;
        return 0;
    }
    if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
        server = GsBrowser_GetServer(DWC_MATCH->browser, 0);
        work = DWC_MATCH;
        work->profileIds[0] = GsServer_GetIntField(server, (const unsigned char *)gDwcMatchPidKey, 0);
        work = DWC_MATCH;
        work->peerAddresses[0] = GsServer_GetAddress(server);
        work = DWC_MATCH;
        work->peerPorts[0] = GsServer_GetPort(server);
        work = DWC_MATCH;
        work->requestProfileId = DWC_MATCH->profileIds[0];
        count = 1;
    } else {
        if (DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
            DWC_MATCH->profileIds[0] = profileId;
        }
        DWC_MATCH->requestProfileId = profileId;
        values[1] = DWC_MATCH->publicAddress;
        values[2] = DWC_MATCH->publicPort;
        count = 3;
    }
    DWC_MATCH->replyTimeout = 6000;
    work = DWC_MATCH;
    work->replyTick = OS_GetTick();
    DWC_MATCH->reserveDeferred = 0;
    if (DWC_MATCH->moveProfileId != 0) {
        command = DWC_CMD_RESERVE_MOVED;
    } else {
        command = DWC_CMD_RESERVE;
    }
    values[0] = DWC_MATCH->matchType;
    work = DWC_MATCH;
    return DwcMatch_SendMatchCommand(command, profileId, work->peerAddresses[0],
                                     DWC_MATCH->peerPorts[0], values, count);
}
