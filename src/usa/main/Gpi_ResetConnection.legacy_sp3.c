#include "../game/buddy_service.h"

#define FREE_AND_CLEAR(pointer) { GsMem_Free(pointer); (pointer) = 0; }

/* Clears buddy, both signatures and requestCount of a profile. */
extern int Gpi_ClearProfileFields(GpConnection **connection, GpProfile *profile, void *unused);

/* Back to the state before a login. The callbacks and the profile table stay. */
int Gpi_ResetConnection(GpConnection **connection) {
    GpConnection *c = *connection;
    int zero;
    int none;

    c->nick[0] = 0;
    c->uniqueNick[0] = 0;
    c->email[0] = 0;
    c->socket = -1;
    c->connectState = GPI_NOT_CONNECTED;
    /* The original clears each buffer pointer twice. */
    c->inputBuffer.len = 0;
    c->inputBuffer.pos = 0;
    c->inputBuffer.capacity = 0;
    FREE_AND_CLEAR(c->inputBuffer.buffer)
    c->inputBuffer.buffer = 0;
    c->lineCapacity = 0;
    FREE_AND_CLEAR(c->line)
    c->line = 0;
    c->outputBuffer.len = 0;
    c->outputBuffer.pos = 0;
    c->outputBuffer.capacity = 0;
    FREE_AND_CLEAR(c->outputBuffer.buffer)
    c->outputBuffer.buffer = 0;
    c->profileUpdates.len = 0;
    c->profileUpdates.pos = 0;
    c->profileUpdates.capacity = 0;
    FREE_AND_CLEAR(c->profileUpdates.buffer)
    c->profileUpdates.buffer = 0;
    c->userUpdates.len = 0;
    c->userUpdates.pos = 0;
    c->userUpdates.capacity = 0;
    FREE_AND_CLEAR(c->userUpdates.buffer)
    c->userUpdates.buffer = 0;
    c->peerSocket = -1;
    c->nextOperationId = 2;
    while (c->operations != 0) {
        Gpi_RemoveOperation(connection, c->operations);
    }
    c->operations = 0;
    c->profileList.numBuddies = 0;
    Gpi_VisitProfiles(connection, Gpi_ClearProfileFields, 0);
    zero = 0;
    c->userId = zero;
    c->profileId = zero;
    c->sessionKey = zero;
    c->numSearches = zero;
    c->hadFatalError = zero;
    c->peers = (GpPeer *)zero;
    none = -1;
    c->status = none;
    c->statusString[0] = zero;
    c->locationString[0] = zero;
    return zero;
}
