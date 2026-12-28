#include <runtime/stdio.h>
#include <runtime/string_compare.h>

#include "../game/buddy_service.h"

extern char gGpiNewProfileReplyKey[], gGpiUnexpectedDataText[], gGpiNewProfileReplyIdKey[], gGpiNewProfileMemoryErrorText[];

/* The answer to OPERATION_NEW_PROFILE: gives the game the number of the profile. */
int Gpi_HandleNewProfileReply(GpConnection **connection, GpOperation *operation, char *line) {
    char value[0x10];
    GpCallback callback;
    int profileId;
    GpNewProfileReply *reply;
    int result;

    if (Gpi_HandleServerError(connection, line, 1) != 0) return GP_SERVER_ERROR;
    if (strncmp((unsigned char *)line, (unsigned char *)gGpiNewProfileReplyKey, 5) != 0) {
        Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiUnexpectedDataText);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    if (Gpi_CopyCommandValue(line, gGpiNewProfileReplyIdKey, value, sizeof(value)) == 0) {
        Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiUnexpectedDataText);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    profileId = atol(value);
    callback = operation->callback;
    if (callback.function != 0) {
        reply = GsMem_Alloc(sizeof(GpNewProfileReply));
        if (reply == 0) {
            Gpi_SetErrorString(connection, gGpiNewProfileMemoryErrorText);
            return GP_OUT_OF_MEMORY;
        }
        reply->profileId = profileId;
        reply->result = GP_NO_ERROR;
        result = Gpi_QueueCallback(connection, callback, reply, operation, CALLBACK_PLAIN);
        if (result != 0) return result;
    }
    Gpi_RemoveOperation(connection, operation);
    return GP_NO_ERROR;
}
