/* Gpi_ExchangePeerMessages: serve one open connection to a buddy: send what is waiting, read what has come,
 * then handle every complete message in the buffer. */
#include "../game/buddy_service.h"

/* The answer for GP_CALLBACK_BUDDY_MESSAGE. */
typedef struct {
    int profile;
    int date;
    char *text;
} Message;

extern char gGpiPeerLogNamePr[];
extern char gGpiPeerOutOfMemoryText[];
extern char gGpiPeerPongText[];

#define CHECK(call) { int error = (call); if (error != 0) return error; }

int Gpi_ExchangePeerMessages(GpConnection **connection, GpPeer *peer) {
    GpConnection *c = *connection;
    int read, closed;
    GpCallback callback;
    char *text;
    int type, length;
    int result;

    if (peer->outputBuffer.len != 0) {
        result = Gpi_FlushOutputBuffer(connection, peer->socket, &peer->outputBuffer, &closed, 1,
                                       gGpiPeerLogNamePr);
        if (closed || result != 0) {
            peer->state = PEER_CLOSED;
            return 0;
        }
    }
    if (peer->outputBuffer.len == 0) {
        CHECK(Gpi_FlushPeerQueue(connection, peer));
        if (peer->state == PEER_CLOSED) return 0;
    }
    result = Gpi_FillInputBuffer(connection, peer->socket, &peer->inputBuffer, &read, &closed,
                                 gGpiPeerLogNamePr);
    if (result != 0) {
        peer->state = PEER_CLOSED;
        return 0;
    }
    if (read > 0) peer->timeout = Gs_GetSeconds(0) + PEER_TIMEOUT_SECONDS;

    do {
        CHECK(Gpi_ReadPeerFrame(connection, &peer->inputBuffer, &text, &type, &length));
        if (text != 0) {
            switch (type) {
            case BUDDY_MESSAGE_TEXT:
                callback = c->callbacks[GP_CALLBACK_BUDDY_MESSAGE];
                if (callback.function != 0) {
                    Message *message = GsMem_Alloc(sizeof(Message));
                    if (message == 0) {
                        Gpi_SetErrorString(connection, gGpiPeerOutOfMemoryText);
                        return GP_OUT_OF_MEMORY;
                    }
                    message->profile = peer->profileId;
                    message->text = Gs_DuplicateString(text);
                    message->date = Gs_GetSeconds(0);
                    CHECK(Gpi_QueueCallback(connection, callback, message, 0,
                                            CALLBACK_BUDDY_MESSAGE));
                }
                break;
            case BUDDY_MESSAGE_PING:
                Gpi_RouteBuddyMessage(connection, peer->profileId, BUDDY_MESSAGE_PONG,
                                      gGpiPeerPongText);
                break;
            case 200:
            case 201:
            case 202:
            case 203:
            case 204:
            case 205:
            case 206:
            case 207:
            case 208:
                Gpi_HandleTransferHeader(connection, peer, type, peer->inputBuffer.buffer, text,
                                         length);
                break;
            }
            Gpi_CompactInputBuffer(connection, &peer->inputBuffer);
        }
    } while (text != 0);

    if (closed) peer->state = PEER_CLOSED;
    return 0;
}
