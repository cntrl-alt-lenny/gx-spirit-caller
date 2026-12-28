#include "../game/buddy_service.h"

/* Sends a message to a player: through the peer connection if there is one, through the server if
 * the player cannot be reached directly (no buddy, or no port), else through a new peer. */
int Gpi_RouteBuddyMessage(GpConnection **connection, int profileId, int type, char *text) {
    GpPeer *peer;
    GpProfile *profile;
    int result;

    peer = Gpi_FindConnectedPeer(connection, profileId);
    if (peer == 0) {
        if (Gpi_FindProfile(connection, profileId, &profile) == 0 || profile->buddy == 0 ||
            profile->buddy->port == 0) {
            return Gpi_AppendBuddyMessage(connection, profileId, type, text);
        }
        peer = Gpi_CreatePeer(connection, profileId, 1);
        if (peer == 0) {
            return GP_OUT_OF_MEMORY;
        }
        if (profile->peerSignature == 0) {
            result = Gpi_RequestPeerProfile(connection, peer);
            if (result != 0) {
                return result;
            }
        } else {
            result = Gpi_ConnectPeer(connection, peer);
            if (result != 0) {
                return result;
            }
        }
    }
    result = Gpi_QueuePeerMessage(connection, peer, type, text);
    if (result == 0) {
        return GP_NO_ERROR;
    }
    return result;
}
