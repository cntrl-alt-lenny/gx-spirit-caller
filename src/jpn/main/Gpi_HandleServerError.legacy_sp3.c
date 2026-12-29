#include <runtime/stdio.h>
#include <runtime/string_compare.h>

#include "../game/buddy_service.h"

extern char gGpiServerErrorTag[];        /* "\\error\\" */
extern char gGpiErrorCodeKey[];        /* "\\err\\" */
extern char gGpiErrorMessageKey[];        /* "\\errmsg\\" */
extern char gGpiServerFatalKey[];        /* "\\fatal\\" */

/* If `line` is an error message of the server: stores its code (if it has one) and its text (empty
 * if it has none), reports it if queueError is set, and returns 1. Returns 0 for any other
 * message. */
int Gpi_HandleServerError(GpConnection **connection, char *line, int queueError) {
    GpConnection *c = *connection;
    char code[16];
    int isFatal;

    if (strncmp((unsigned char *)line, (unsigned char *)gGpiServerErrorTag, 7) == 0) {
        if (Gpi_CopyCommandValue(line, gGpiErrorCodeKey, code, sizeof(code)) != 0) {
            c->errorCode = atol(code);
        }
        if (Gpi_CopyCommandValue(line, gGpiErrorMessageKey, c->errorMessage, GP_ERROR_MESSAGE_SIZE)
            == 0) {
            c->errorMessage[0] = 0;
        }
        if (queueError != 0) {
            isFatal = strstr((unsigned char *)line, (unsigned char *)gGpiServerFatalKey) != 0 ? 1 : 0;
            Gpi_QueueError(connection, GP_SERVER_ERROR, isFatal ? GP_FATAL : GP_NON_FATAL);
        }
        return 1;
    }
    return 0;
}
