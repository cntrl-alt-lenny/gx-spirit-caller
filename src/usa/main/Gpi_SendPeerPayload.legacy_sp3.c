#include <runtime/stdio.h>
#include "../game/buddy_service.h"

extern char gGpiPeerAssertText[], gGpiPeerFileName[], gGpiEmptyPeerPayload[], gGpiPeerMessageHeaderFormat[];

/* Sends the length, the payload and a zero, and gives the peer its full time again. A null payload
 * is replaced by the text at gGpiEmptyPeerPayload; a length of -1 means a text. */
int Gpi_SendPeerPayload(GpConnection **connection, GpPeer *peer, const char *payload, int length) {
    char header[32];
    int result;

    if (peer == 0) {
        Assert_Fail(gGpiPeerAssertText, gGpiPeerFileName, 0, 0x389);
    }
    if (payload == 0) {
        payload = gGpiEmptyPeerPayload;
    }
    if (length == -1) {
        length = Runtime_GetStringLength(payload);
    }
    sprintf(header, gGpiPeerMessageHeaderFormat, length);
    result = Gpi_SendPeerString(connection, peer, header);
    if (result != 0) {
        return result;
    }
    result = Gpi_SendPeerBytes(connection, peer, payload, length);
    if (result != 0) {
        return result;
    }
    result = Gpi_SendPeerChar(connection, peer, 0);
    if (result != 0) {
        return result;
    }
    peer->timeout = Gs_GetSeconds(0) + PEER_TIMEOUT_SECONDS;
    return GP_NO_ERROR;
}
