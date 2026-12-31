#include "../game/dwc_peers.h"
#include "../game/peer_socket.h"
#include "../game/dwc_match.h"

struct Gt2Connection;
extern struct Gt2Connection **Dwc_FindConnectionSlotById(int profileId, int count);

/* Drops a player: closes its connection and returns 1. If none is found, removes the player from
 * the arrays of peers, if it is there, and returns 0. */
int DwcMatch_ClosePlayerConnection(int profileId) {
    int count;
    struct Gt2Connection **connection;

    DWC_MATCH->subjectProfileId = profileId;
    count = DWC_MATCH->peerCount + 1;
    connection = Dwc_FindConnectionSlotById(profileId, count);
    if (connection != 0) {
        DWC_MATCH->closeState = 2;
        Gt2_CloseConnectionNow(*connection);
        DWC_MATCH->closeState = 0;
        return 1;
    }
    count = DWC_MATCH->peerCount + 1;
    DwcMatch_RemovePeerByProfileId(profileId, count);
    return 0;
}
