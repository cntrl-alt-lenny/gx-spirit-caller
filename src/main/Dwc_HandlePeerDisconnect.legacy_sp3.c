/* Dwc_HandlePeerDisconnect: a connection to another console was closed. After an error only that is reported.
 * After an ordinary close take the player out of the match, tell the game if the player was fully
 * in it, and leave the match when the last player is gone; a host stays unless this
 * console closes all connections. */
#include "game/dwc_session.h"

enum { CLOSED_HERE, CLOSED_THERE, CLOSED_BY_ERROR, CLOSED_BY_ERROR_3, CLOSED_OUT_OF_MEMORY };
enum { DETAIL_CONNECTION = -7600, DETAIL_MEMORY = -7601 };

extern struct Gt2Connection *gDwcConnectionSlots[32];       /* the connections, by slot */
extern char gDwcOnlineEmptyStatusText[];        /* an empty text */

extern int Dwc_RemovePlayer(int playerId);
extern int DwcFriends_SetPresence(int status, char *statusString, char *locationString);
extern int DwcFriends_FindFriendIndex(int profileId);
extern int DwcMatch_IsWorkMissing(int connection);
extern int DwcMatch_PublishHostCapacity(void);
extern int DwcMatch_RemovePeerAt(int index, int count);
extern int DwcMatch_RecoverPeerUnlessClosing(int profileId);
extern int DwcMatch_HandleDisconnectDuringMatch(int error, int detail, int profileId);
extern void DwcMatch_ResetReportedCounts(void);
extern void DwcData_ResetPlayerSlot(int playerId);
struct Gt2Connection;
extern void *Gt2_GetConnectionData(struct Gt2Connection *connection);
extern void GsNat_FreeNegotiations(void);
extern void GsReport_ReportStateChange(struct GsReport *report);

void Dwc_HandlePeerDisconnect(struct Gt2Connection *connection, int reason) {
    int playerId;
    int profileId = 0;
    int detail;
    int isKnown;
    int error;
    int isHost = 0;
    DwcPeerData *peer;
    DwcSession *session;

    if (DwcMatch_IsWorkMissing((int)connection)) {
        return;
    }
    switch (reason) {
    case CLOSED_HERE:
    case CLOSED_THERE:
        error = 0;
        break;
    case CLOSED_BY_ERROR:
    case CLOSED_BY_ERROR_3:
        error = DWC_ERROR_NETWORK;
        detail = DETAIL_CONNECTION;
        break;
    case CLOSED_OUT_OF_MEMORY:
        error = DWC_ERROR_FATAL;
        detail = DETAIL_MEMORY;
        break;
    }
    if (error == 0) {
        peer = (DwcPeerData *)Gt2_GetConnectionData(connection);
        if (!peer) {
            return;
        }
        playerId = peer->playerId;
        isKnown = 1;
        if (!(gDwcControl->match.playerMask & (1 << playerId))) {
            isKnown = 0;
        }
        DwcData_ResetPlayerSlot(playerId);
        if ((gDwcControl->match.type == DWC_MATCH_HOST && reason == CLOSED_HERE)
            || (gDwcControl->match.type == DWC_MATCH_JOIN && playerId == 0)) {
            isHost = 1;
        }
        profileId = Dwc_RemovePlayer(playerId);
        gDwcConnectionSlots[peer->slot] = 0;
        gDwcControl->match.peerCount--;
        gDwcControl->match.numPlayers--;
    }
    if (gDwcControl->isClosing == 0 && gDwcControl->state == DWC_SESSION_MATCHED && isKnown == 0) {
        if (gDwcControl->match.type != DWC_MATCH_HOST) {
            return;
        }
        if (error != 0) {
            return;
        }
        DwcMatch_PublishHostCapacity();
        DwcMatch_RecoverPeerUnlessClosing(profileId);
        return;
    }
    if (DwcMatch_HandleDisconnectDuringMatch(error, detail, profileId)) {
        return;
    }
    if (error != 0) {
        Dwc_SetError(error, detail);
        return;
    }
    if (gDwcControl->isClosing == 0
        && (gDwcControl->match.type == DWC_MATCH_HOST
            || gDwcControl->match.type == DWC_MATCH_JOIN)) {
        int i = gDwcControl->match.peerCount + 2;

        if (gDwcControl->match.peerIds[i] != 0) {
            gDwcControl->match.playerIds[gDwcControl->match.peerCount + 1] =
                gDwcControl->match.playerIds[i];
            DwcMatch_RemovePeerAt(gDwcControl->match.peerCount + 1,
                                  gDwcControl->match.peerCount + 3);
        }
    }
    if (gDwcControl->match.type == DWC_MATCH_HOST) {
        if (gDwcControl->isClosing == 0) {
            DwcMatch_PublishHostCapacity();
        } else if (gDwcControl->match.peerCount == 0) {
            DwcFriends_SetPresence(DWC_PRESENCE_ONLINE, gDwcOnlineEmptyStatusText, 0);
        }
    } else if (gDwcControl->match.peerCount == 0) {
        DwcFriends_SetPresence(DWC_PRESENCE_ONLINE, gDwcOnlineEmptyStatusText, 0);
    }
    if (gDwcControl->match.type == DWC_MATCH_ANYBODY
        || gDwcControl->match.type == DWC_MATCH_FRIENDS) {
        gDwcControl->match.maxPlayers = gDwcControl->match.numPlayers;
        GsReport_ReportStateChange(gDwcControl->match.report);
    }
    session = gDwcControl;
    if (session->closedCallback != 0 && isKnown != 0) {
        int friendIndex, arg;

        /* The original keeps "closed here" in the register of isKnown. */
        isKnown = reason == CLOSED_HERE ? 1 : 0;
        friendIndex = DwcFriends_FindFriendIndex(profileId);
        arg = session->closedArg;
        gDwcControl->closedCallback(error, isKnown, isHost, playerId, friendIndex, arg);
    }
    if (gDwcControl->isClosing == 0 && gDwcControl->match.type == DWC_MATCH_HOST) {
        return;
    }
    if (gDwcControl->match.peerCount != 0) {
        return;
    }
    GsNat_FreeNegotiations();
    DwcMatch_ResetReportedCounts();
    Dwc_SetSessionState(DWC_SESSION_ONLINE);
}
