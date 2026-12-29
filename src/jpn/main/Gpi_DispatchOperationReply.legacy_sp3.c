#include "../game/buddy_service.h"

extern char gGpiInvalidOperationTypeLog[], gGpiInvalidOperationTypeAssertText[], gGpiOperationFileName[];

/* Gives an answer of the server to the function for the type of the operation. */
int Gpi_DispatchOperationReply(GpConnection **connection, GpOperation *operation, char *line) {
    int result = GP_NO_ERROR;

    switch (operation->type) {
    case OPERATION_LOGIN: result = Gpi_HandleLoginReply(connection, operation, line); break;
    case OPERATION_NEW_PROFILE:
        result = Gpi_HandleNewProfileReply(connection, operation, line);
        break;
    case OPERATION_GET_PROFILE: result = Gpi_HandleProfileReply(connection, operation, line); break;
    case OPERATION_4: result = Gpi_HandleRnReply(connection, operation, line); break;
    default:
        Gpi_IgnoreDebugMessage((int)connection, gGpiInvalidOperationTypeLog, operation->type);
        Assert_Fail(gGpiInvalidOperationTypeAssertText, gGpiOperationFileName, 0, 0x146);
        break;
    }
    if (result != GP_NO_ERROR) operation->result = result;
    return result;
}
