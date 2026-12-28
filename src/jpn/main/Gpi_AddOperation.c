#include "../game/buddy_service.h"

extern char gGpiOperationOutOfMemoryText[];

/* Puts a new operation at the head of the list. It owns `data` from then on. */
int Gpi_AddOperation(GpConnection **connection, int type, void *data, GpOperation **out, int wait,
                     GpCallbackFunction callback, void *user) {
    GpConnection *c = *connection;
    GpOperation *operation = (GpOperation *)GsMem_Alloc(sizeof(GpOperation));

    if (operation == 0) {
        Gpi_SetErrorString(connection, gGpiOperationOutOfMemoryText);
        return GP_OUT_OF_MEMORY;
    }

    operation->type = type;
    operation->data = data;
    operation->wait = wait;
    operation->state = 0;

    if (type == OPERATION_LOGIN) {
        operation->id = 1;
    } else {
        int id = c->nextOperationId;

        c->nextOperationId = id + 1;
        operation->id = id;
        /* After an overflow: 0 and 1 are not free. */
        if (c->nextOperationId < 2) {
            c->nextOperationId = 2;
        }
    }

    operation->result = GP_NO_ERROR;
    operation->callback.function = callback;
    operation->callback.user = user;
    operation->next = c->operations;
    c->operations = operation;
    *out = operation;
    return GP_NO_ERROR;
}
