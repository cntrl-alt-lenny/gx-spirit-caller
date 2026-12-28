#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>
#include "../game/buddy_service.h"
#include "game/types.h"

#define FINAL_LENGTH 7          /* of \final\ */
#define LINE_GROWTH 0x800

extern char gGpiServerBufferName[];
extern char gGpiServerReadError[];
extern char gGpiServerFinalDelimiter[];    /* \final\ */
extern char gGpiCommandDebugFormat[];
extern char gGpiServerMessagesOutOfMemoryText[];
extern char gGpiServerMessageIdKey[];    /* \id\ */
extern char gGpiNoMatchingOperationLog[];
extern char gGpiBuddyMessagePrefix[];    /* \bm\ */
extern char gGpiKaTag[];    /* \ka\ */
extern char gGpiUnsolicitedMessageLog[];
extern char gGpiServerClosedErrorText[];

/* Sends what is waiting, receives, and handles every complete message. One with an id answers an
 * operation; the others are errors, buddy messages or \ka\, which needs no action. Repeats while
 * an operation that is not a search is waited for. */
int Gpi_ProcessServerMessages(GpConnection **connection) {
    GpOperation *operation;
    int length;
    int isClosed = 0;
    GpConnection *c = *connection;
    int result;
    char *p;

    do {
        Gpi_FlushProfileUpdates(connection, &c->outputBuffer);
        result = Gpi_FlushOutputBuffer(connection, c->socket, &c->outputBuffer, &isClosed, 1,
                                       gGpiServerBufferName);
        if (result != 0) {
            return result;
        }
        result = Gpi_FillInputBuffer(connection, c->socket, &c->inputBuffer, &length, &isClosed,
                                     gGpiServerBufferName);
        if (result != 0) {
            if (result != GP_CONNECTION_FAILED) {
                return result;
            }
            Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiServerReadError);
            Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
            return GP_CONNECTION_FAILED;
        }
        while ((p = (char *)strstr((u8 *)c->inputBuffer.buffer, (u8 *)gGpiServerFinalDelimiter)) != 0) {
            /* Move the message from the input buffer to `line`. */
            *p = 0;
            Gpi_IgnoreDebugMessage((int)connection, gGpiCommandDebugFormat, c->inputBuffer.buffer);
            length = p - c->inputBuffer.buffer;
            if (length > c->lineCapacity) {
                int growth = length;
                char *newLine;

                if (growth < LINE_GROWTH) {
                    growth = LINE_GROWTH;
                }
                c->lineCapacity += growth;
                newLine = GsMem_ResizeBlock(c->line, c->lineCapacity + 1);
                if (newLine == 0) {
                    Gpi_SetErrorString(connection, gGpiServerMessagesOutOfMemoryText);
                    return GP_OUT_OF_MEMORY;
                }
                c->line = newLine;
            }
            memcpy(c->line, c->inputBuffer.buffer, length + 1);
            c->inputBuffer.len -= (p + FINAL_LENGTH) - c->inputBuffer.buffer;
            memmove(c->inputBuffer.buffer, p + FINAL_LENGTH, c->inputBuffer.len + 1);
            p = c->line;
            {
                char *idKey = (char *)strstr((u8 *)p, (u8 *)gGpiServerMessageIdKey);

                if (idKey != 0) {
                    int id = atol(idKey + 4);

                    if (Gpi_FindOperation(connection, &operation, id) == 0) {
                        Gpi_IgnoreDebugMessage((int)connection, gGpiNoMatchingOperationLog, id);
                    } else {
                        result = Gpi_DispatchOperationReply(connection, operation, c->line);
                        if (result != 0) {
                            return result;
                        }
                    }
                } else {
                    if (Gpi_HandleServerError(connection, p, 1) != 0) {
                        return GP_SERVER_ERROR;
                    }
                    p = c->line;
                    if (strncmp((u8 *)p, (u8 *)gGpiBuddyMessagePrefix, 4) == 0) {
                        result = Gpi_HandleBuddyMessage(connection, p);
                        if (result != 0) {
                            return result;
                        }
                    } else if (strncmp((u8 *)p, (u8 *)gGpiKaTag, 10) != 0) {
                        Gpi_IgnoreDebugMessage((int)connection, gGpiUnsolicitedMessageLog);
                    }
                }
            }
        }
        if (isClosed != 0) {
            c->connectState = GPI_DISCONNECTED;
            Gpi_SetError(connection, GP_ERROR_CONNECTION_CLOSED, gGpiServerClosedErrorText);
            Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
            return GP_NO_ERROR;
        }
        result = Gpi_HasBlockingOperation(connection);
        if (result != 0) {
            Gs_Sleep(10);
        }
    } while (result != 0);
    return GP_NO_ERROR;
}
