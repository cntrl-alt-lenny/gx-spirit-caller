#include "../game/buddy_service.h"

extern char gGpiPeerAssertText[], gGpiPeerFileName[], gGpiPeerMessageAssertText[];
extern char gGpiPeerMessageKey[], gGpiPeerWriteLengthKey[], gGpiPeerMessageTextKey[];  /* \m\, \len\ and \msg\ */

/* Builds a message for a peer and adds it to the list of those that are sent when connected. */
int Gpi_QueuePeerMessage(GpConnection **connection, GpPeer *peer, int type, const char *text) {
    int length;
    int result;

    if (peer == 0) {
        Assert_Fail(gGpiPeerAssertText, gGpiPeerFileName, 0, 0x340);
    }
    if (text == 0) {
        Assert_Fail(gGpiPeerMessageAssertText, gGpiPeerFileName, 0, 0x341);
    }
    length = Runtime_GetStringLength(text);
    GpPeerMessage message = {0};
    message.type = type;
    result = Gpi_AppendString(connection, &message.buffer, gGpiPeerMessageKey);
    if (result != 0) {
        return result;
    }
    result = Gpi_AppendInt(connection, &message.buffer, type);
    if (result != 0) {
        return result;
    }
    result = Gpi_AppendString(connection, &message.buffer, gGpiPeerWriteLengthKey);
    if (result != 0) {
        return result;
    }
    result = Gpi_AppendInt(connection, &message.buffer, length);
    if (result != 0) {
        return result;
    }
    result = Gpi_AppendString(connection, &message.buffer, gGpiPeerMessageTextKey);
    if (result != 0) {
        return result;
    }
    message.textStart = message.buffer.len;
    result = Gpi_AppendBytes(connection, &message.buffer, text, length);
    if (result != 0) {
        return result;
    }
    result = Gpi_AppendChar(connection, &message.buffer, 0);
    if (result != 0) {
        return result;
    }
    DArray_AppendItem(peer->messages, &message);
    /* The original passes what is left in r0 to Gs_GetSeconds. */
    peer->timeout = Gs_GetSeconds(0) + PEER_TIMEOUT_SECONDS;
    return GP_NO_ERROR;
}
