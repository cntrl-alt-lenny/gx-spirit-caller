#include <runtime/string.h>
#include "../game/buddy_service.h"

extern char gGpiOutputBufferAssertText[], gGpiBufferFileName[], gGpiOutputLengthAssertText[], gGpiBufferPosAssertText[], gGpiOutputPositionAssertText[];

/* Sends as much as the socket takes. `compact`: remove what was sent from the buffer, for a buffer
 * whose `pos` is 0; otherwise only `pos` moves on. `isClosed` may be null, and is only written if
 * there was something to send. */
int Gpi_FlushOutputBuffer(GpConnection **connection, int socket, GpBuffer *outputBuffer,
                          int *isClosed, int compact, char *name) {
    int len, total, remaining;
    char *buffer;
    int pos;
    int result, closed, bytesSent;

    if (!outputBuffer) {
        Assert_Fail(gGpiOutputBufferAssertText, gGpiBufferFileName, 0, 0x1b9);
    }
    total = 0;
    len = outputBuffer->len;
    pos = outputBuffer->pos;
    buffer = outputBuffer->buffer;
    remaining = len - pos;
    if (remaining == 0) {
        return GP_NO_ERROR;
    }
    do {
        result = Gpi_SendSocketBytes(connection, socket, buffer + (pos + total), remaining, &closed,
                                     &bytesSent, name);
        if (result != 0) {
            return result;
        }
        if (bytesSent != 0) {
            total += bytesSent;
            remaining -= bytesSent;
        }
    } while (bytesSent != 0 && remaining != 0);
    if (compact) {
        if (total > 0) {
            memmove(buffer, buffer + total, remaining + 1);
            len -= total;
        }
    } else {
        pos += total;
    }
    if (len < 0) {
        Assert_Fail(gGpiOutputLengthAssertText, gGpiBufferFileName, 0, 0x1de);
    }
    if (pos < 0) {
        Assert_Fail(gGpiBufferPosAssertText, gGpiBufferFileName, 0, 0x1df);
    }
    if (pos > len) {
        Assert_Fail(gGpiOutputPositionAssertText, gGpiBufferFileName, 0, 0x1e0);
    }
    outputBuffer->len = len;
    outputBuffer->pos = pos;
    if (isClosed) {
        *isClosed = closed;
    }
    return GP_NO_ERROR;
}
