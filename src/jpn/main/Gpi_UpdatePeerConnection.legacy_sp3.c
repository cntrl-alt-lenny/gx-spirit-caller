#include <runtime/string_compare.h>
#include "../game/buddy_service.h"

extern char gGpiPeerConnectError[], gGpiPeerAuthTag[], gGpiPeerProfileIdKey[], gGpiPeerNickKey[];
extern char gGpiPeerSignatureKey[], gGpiPeerFinalTag[], gGpiPeerLogNamePr[], gGpiPeerAnackTag[];
extern char gGpiBuddyAuthError[], gGpiPeerAuthAckCommand[], gGpiBuddyMessageParseError[], gGpiPeerFalseAssertText[], gGpiPeerFileName[];

/* One step of a connection to a peer that this console started. */
int Gpi_UpdatePeerConnection(GpConnection **connection, GpPeer *peer) {
    GpConnection *c = *connection;
    int state, bytesRead, isClosed;
    GpProfile *profile;
    int result;
    char *end;
    char *text;
    GpPeer *other;
    int isUnused;

    switch (peer->state) {
    case PEER_WAIT_PROFILE:
        break;
    case PEER_HAS_PROFILE:
        result = Gpi_ConnectPeer(connection, peer);
        if (result != GP_NO_ERROR) {
            return result;
        }
        break;
    case PEER_CONNECTING:
        result = Gpi_PollConnection(connection, peer->socket, &state);
        if (result != GP_NO_ERROR) {
            return result;
        }
        if (state == GPI_DISCONNECTED) {
            Gpi_SetErrorString(connection, gGpiPeerConnectError);
            return GP_CONNECTION_FAILED;
        }
        if (state == GPI_CONNECTED) {
            isUnused = 1;
            if (Gpi_FindProfile(connection, peer->profileId, &profile) == 0) {
                Gpi_SetErrorString(connection, gGpiPeerConnectError);
                return GP_CONNECTION_FAILED;
            }
            Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerAuthTag);
            Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerProfileIdKey);
            Gpi_AppendInt(connection, &peer->outputBuffer, c->profileId);
            Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerNickKey);
            Gpi_AppendString(connection, &peer->outputBuffer, c->nick);
            Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerSignatureKey);
            Gpi_AppendString(connection, &peer->outputBuffer, profile->peerSignature);
            Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerFinalTag);
            /* The signature stays if another connection to this profile still needs it. */
            for (other = c->peers; other != 0; other = other->next) {
                if (other->profileId == peer->profileId && other != peer &&
                    other->state <= PEER_CONNECTING) {
                    isUnused = 0;
                }
            }
            if (isUnused != 0) {
                GsMem_Free(profile->peerSignature);
                profile->peerSignature = 0;
                if (Gpi_IsProfileUnused(profile) != 0) {
                    Gpi_RemoveProfile(connection, profile);
                }
            }
            peer->state = GPI_PEER_WAITING;
        }
        break;
    case GPI_PEER_WAITING:
        result = Gpi_FillInputBuffer(connection, peer->socket, &peer->inputBuffer, &bytesRead,
                                     &isClosed, gGpiPeerLogNamePr);
        if (result != GP_NO_ERROR) {
            return result;
        }
        end = (char *)strstr((unsigned char *)peer->inputBuffer.buffer,
                (const unsigned char *)gGpiPeerFinalTag);
        if (end != 0) {
            *end = 0;
            text = peer->inputBuffer.buffer;
            if (strncmp((const unsigned char *)text,
                    (const unsigned char *)gGpiPeerAnackTag, 7) == 0) {
                peer->refusals = peer->refusals + 1;
                if (peer->refusals > 1) {
                    Gpi_SetErrorString(connection, gGpiBuddyAuthError);
                    return GP_CONNECTION_FAILED;
                }
                result = Gpi_RequestPeerProfile(connection, peer);
                if (result != GP_NO_ERROR) {
                    return result;
                }
            } else if (strncmp((const unsigned char *)text,
                    (const unsigned char *)gGpiPeerAuthAckCommand, 6) != 0) {
                Gpi_SetErrorString(connection, gGpiBuddyMessageParseError);
                return GP_CONNECTION_FAILED;
            }
            peer->state = PEER_CONNECTED;
            peer->inputBuffer.len = 0;
        }
        break;
    default:
        Assert_Fail(gGpiPeerFalseAssertText, gGpiPeerFileName, 0, 0x9f);
        break;
    }
    if (peer->outputBuffer.len > 0) {
        result = Gpi_FlushOutputBuffer(connection, peer->socket, &peer->outputBuffer, &isClosed, 1,
                                       gGpiPeerLogNamePr);
        if (isClosed != 0 || result != GP_NO_ERROR) {
            peer->state = PEER_CLOSED;
        }
    }
    return GP_NO_ERROR;
}
