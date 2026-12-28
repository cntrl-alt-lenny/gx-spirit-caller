#include "../game/buddy_service.h"

/* Only notes the error; Gpi_QueueError tells the game. */
void Gpi_SetError(GpConnection **connection, int errorCode, char *message) {
    GpConnection *c = *connection;

    Gpi_CopyString(c->errorMessage, message, GP_ERROR_MESSAGE_SIZE);
    c->errorCode = errorCode;
}
