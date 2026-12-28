#include <runtime/string_compare.h>
#include "../game/buddy_service.h"

extern char gGpiRnReplyKey[];            /* \rn\ */
extern char gGpiRnUnexpectedDataError[];
extern char gGpiRnReplyMemoryErrorText[];

/* Handles the server's answer to OPERATION_4. The game only gets the result. */
int Gpi_HandleRnReply(GpConnection **connection, GpOperation *operation, char *line) {
    GpCallback callback;
    int *reply;
    int result;

    if (Gpi_HandleServerError(connection, line, 1) != 0) {
        return GP_SERVER_ERROR;
    }
    if (strncmp((unsigned char *)line, (unsigned char *)gGpiRnReplyKey, 4) != 0) {
        Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiRnUnexpectedDataError);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    callback = operation->callback;
    if (callback.function != 0) {
        reply = (int *)GsMem_Alloc(sizeof(int));
        if (reply == 0) {
            Gpi_SetErrorString(connection, gGpiRnReplyMemoryErrorText);
            return GP_OUT_OF_MEMORY;
        }
        *reply = GP_NO_ERROR;
        result = Gpi_QueueCallback(connection, callback, reply, operation, CALLBACK_PLAIN);
        if (result != 0) {
            return result;
        }
    }
    Gpi_RemoveOperation(connection, operation);
    return GP_NO_ERROR;
}
