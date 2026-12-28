#include "../game/buddy_service.h"

/* Asks the server for the profile, because its signature is needed to connect to the peer. */
int Gpi_RequestPeerProfile(GpConnection **connection, GpPeer *peer) {
    GpOperation *operation;
    int result;

    result = Gpi_AddOperation(connection, OPERATION_GET_PROFILE, 0, &operation, 0, 0, 0);
    if (result != 0) {
        return result;
    }
    result = Gpi_AppendProfileRequest(connection, peer->profileId, operation->id);
    if (result == 0) {
        peer->state = PEER_WAIT_PROFILE;
        return GP_NO_ERROR;
    }
    return result;
}
