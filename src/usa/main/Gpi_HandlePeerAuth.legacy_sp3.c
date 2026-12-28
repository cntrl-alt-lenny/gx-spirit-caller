#include <runtime/stdio.h>
#include <runtime/string_compare.h>
#include "../game/buddy_service.h"
#include "game/types.h"

extern char gGpiPeerFileName[];
extern char gGpiPeerLogNamePr[];
extern char gGpiPeerWaitingAssertText[];
extern char gGpiPeerFinalTag[];    /* \final\ */
extern char gGpiPeerAuthTag[];    /* \auth\ */
extern char gGpiPeerProfileIdKey[];    /* \pid\ */
extern char gGpiPeerNickKey[];    /* \nick\ */
extern char gGpiPeerSignatureKey[];    /* \sig\ */
extern char gGpiPeerAuthHashFormat[];    /* %s%d%d */
extern char gGpiPeerAnackTag[];    /* \anack\ */
extern char gGpiPeerAuthAckCommand[];    /* \aack\ */

#define REFUSE { \
    peer->state = PEER_CLOSED; \
    return GP_NO_ERROR; \
}

/* The first message of a player who connects to us. Its signature must be the digest of our
 * password, our profile id and theirs. */
int Gpi_HandlePeerAuth(GpConnection **connection, GpPeer *peer) {
    GpConnection *c = *connection;
    int bytesRead, isClosed;
    char number[16], nick[GP_NICK_SIZE], signature[GP_DIGEST_SIZE], digest[GP_DIGEST_SIZE];
    char text[256];
    char *end;
    char *message;
    int profileId, result;

    if (peer->state != GPI_PEER_WAITING) {
        Assert_Fail(gGpiPeerWaitingAssertText, gGpiPeerFileName, 0, 0xc1);
    }
    result = Gpi_FillInputBuffer(connection, peer->socket, &peer->inputBuffer, &bytesRead,
                                 &isClosed, gGpiPeerLogNamePr);
    if (result != 0) {
        return result;
    }
    if (isClosed != 0) {
        REFUSE
    }
    end = (char *)strstr((u8 *)peer->inputBuffer.buffer, (u8 *)gGpiPeerFinalTag);
    if (end != 0) {
        *end = 0;
        message = peer->inputBuffer.buffer;
        if (strncmp((u8 *)message, (u8 *)gGpiPeerAuthTag, 6) == 0) {
            if (Gpi_CopyCommandValue(message, gGpiPeerProfileIdKey, number, sizeof(number)) == 0) {
                REFUSE
            }
            profileId = atol(number);
            if (Gpi_CopyCommandValue(peer->inputBuffer.buffer, gGpiPeerNickKey, nick,
                                     sizeof(nick)) == 0) {
                REFUSE
            }
            if (Gpi_CopyCommandValue(peer->inputBuffer.buffer, gGpiPeerSignatureKey, signature,
                                     sizeof(signature)) == 0) {
                REFUSE
            }
            sprintf(text, gGpiPeerAuthHashFormat, c->password, c->profileId, profileId);
            Gs_FormatDigestHex(text, Runtime_GetStringLength(text), digest);
            if (strcmp((u8 *)signature, (u8 *)digest) != 0) {
                Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerAnackTag);
                Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerFinalTag);
                REFUSE
            } else {
                Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerAuthAckCommand);
                Gpi_AppendString(connection, &peer->outputBuffer, gGpiPeerFinalTag);
                peer->state = PEER_CONNECTED;
                peer->profileId = profileId;
            }
        } else {
            REFUSE
        }
        peer->inputBuffer.len = 0;
    }
    return GP_NO_ERROR;
}
