/* DwcMatch_HandleBrowserEvent: the server list, where consoles that look for a match stand, has
 * sent something. When a list is complete, go on with what it was asked for; if what was wanted is
 * not in it, ask again later. Three results are tested only to return either way, as in the
 * original. */
#include "../game/dwc_session.h"
#include "../game/network_text.h"
#include <nitro/os_time.h>

enum { EVENT_SERVER_FOUND = 0, EVENT_LIST_COMPLETE = 4, EVENT_ERROR = 5 };
enum { ASK_AGAIN_LATER = 2 };

struct GsServer;

extern void DwcMatch_SetState(int state);
extern void DwcMatch_IgnoreBrowserEvent0(void *unused0);
extern int GsBrowser_GetServerCount(struct GsBrowser *browser);
extern struct GsServer *GsBrowser_GetServer(struct GsBrowser *browser, int index);
extern void GsBrowser_RemoveServer(struct GsBrowser *browser, struct GsServer *server);
extern int DwcMatch_CheckServerFields(void *server);
extern int GsServer_GetAddress(void *server);
struct GsServer;
extern unsigned short GsServer_GetPort(struct GsServer *server);
extern int DwcMatch_FilterServers(int isSorting);
extern void DwcMatch_PromoteWeightedServer(void);
extern int DwcMatch_RequestMatch(int profileId, int sendLater);
extern int DwcMatch_CheckCommandResult(int result);
extern int DwcMatch_SendHostChangeAndDisconnect(void);
extern int DwcMatch_CancelPeerRequest(int profileId);
extern int DwcMatch_RequestNextFriendMatch(int sendLater, int stayOnCurrent, int lastProfileId);
extern int DwcMatch_StartPeerConnection(int side, unsigned int cookie, void *server);
extern int DwcMatch_CheckNatResult(int result);
extern int DwcMatch_CheckBrowserResult(int result);
extern int DwcMatch_QueryServers(int profileId);
extern int GsServer_GetIntField(struct GsServer *server, const unsigned char *name, int fallback);

void DwcMatch_HandleBrowserEvent(struct GsBrowser *browser, int event,
                                 struct GsServer *newServer, void *unused) {
    int i;
    int value;
    struct GsServer *server;
    DwcMatchWork *work;

    switch (event) {
    case EVENT_SERVER_FOUND:
        DwcMatch_IgnoreBrowserEvent0(newServer);
        return;
    case EVENT_LIST_COMPLETE:
        for (i = 0; i < GsBrowser_GetServerCount(browser); i++) {
            server = GsBrowser_GetServer(browser, i);
            if (!DwcMatch_CheckServerFields(server)) {
                GsBrowser_RemoveServer(browser, server);
                i--;
            }
        }
        switch (DWC_MATCH->state) {
        case DWC_MATCH_STATE_FIND_SELF:
            for (i = 0; i < GsBrowser_GetServerCount(browser); i++) {
                server = GsBrowser_GetServer(browser, i);
                if (DWC_MATCH->publicAddress
                    && DWC_MATCH->publicAddress == GsServer_GetAddress(server)
                    && DWC_MATCH->publicPort
                    && DWC_MATCH->publicPort == GsServer_GetPort(server)) {
                    break;
                }
            }
            if (i < GsBrowser_GetServerCount(browser)) {
                DwcMatch_SetState(DWC_MATCH_STATE_SEARCH);
                DWC_MATCH->requestedId = 0;
                if (DwcMatch_CheckBrowserResult(
                        DwcMatch_QueryServers(DWC_MATCH->requestedId))) {
                    return;
                }
                return;
            }
            DWC_MATCH->queryDelay = ASK_AGAIN_LATER;
            work = DwcMatch_GetWork();
            work->queryTick = OS_GetTick();
            return;
        case DWC_MATCH_STATE_SEARCH:
            DwcMatch_FilterServers(1);
            DwcMatch_PromoteWeightedServer();
            if (GsBrowser_GetServerCount(browser)) {
                if (DwcMatch_CheckCommandResult(DwcMatch_RequestMatch(0, 0))) {
                    return;
                }
                DwcMatch_SetState(DWC_MATCH_STATE_REQUEST);
                DWC_MATCH->queryDelay = 0;
                return;
            }
            DWC_MATCH->queryDelay = ASK_AGAIN_LATER;
            work = DwcMatch_GetWork();
            work->queryTick = OS_GetTick();
            return;
        case DWC_MATCH_STATE_LOOK_UP:
            while (GsBrowser_GetServerCount(browser)) {
                server = GsBrowser_GetServer(browser, 0);
                value = GsServer_GetAddress(server);
                if (value == DWC_MATCH->wantedAddress) {
                    value = GsServer_GetPort(server);
                    if (value == DWC_MATCH->wantedPort) {
                        break;
                    }
                }
                GsBrowser_RemoveServer(browser, server);
            }
            if (GsBrowser_GetServerCount(browser)) {
                value = GsServer_GetIntField(GsBrowser_GetServer(browser, 0),
                                             (unsigned char *)gDwcMatchPidKey, 0);
                if (DWC_MATCH->type == DWC_MATCH_FRIENDS
                    && value == DWC_MATCH->peerIds[0]) {
                    if (DwcMatch_FilterServers(0)) {
                        if (DWC_MATCH->peerCount
                            && DwcMatch_CheckCommandResult(DwcMatch_SendHostChangeAndDisconnect())) {
                            return;
                        }
                    } else {
                        if (DwcMatch_CheckCommandResult(
                                (int)DwcMatch_CancelPeerRequest(DWC_MATCH->peerIds[0]))) {
                            return;
                        }
                        DwcMatch_SetState(DWC_MATCH_STATE_REQUEST);
                        if (DwcMatch_CheckCommandResult(DwcMatch_RequestNextFriendMatch(
                                0, 0, DWC_MATCH->peerIds[0]))) {
                            return;
                        }
                        return;
                    }
                }
                DwcMatch_SetState(DWC_MATCH_STATE_NAT);
                if (DwcMatch_CheckNatResult(
                        DwcMatch_StartPeerConnection(0, 0, GsBrowser_GetServer(browser, 0)))) {
                    return;
                }
                return;
            }
            DWC_MATCH->queryDelay = ASK_AGAIN_LATER;
            work = DwcMatch_GetWork();
            work->queryTick = OS_GetTick();
            return;
        }
        return;
    case EVENT_ERROR:
        return;
    }
}
