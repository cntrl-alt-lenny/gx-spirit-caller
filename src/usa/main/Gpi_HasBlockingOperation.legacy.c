#include "../game/buddy_service.h"

int Gpi_HasBlockingOperation(GpConnection **connection) {
    GpOperation *operation = (*connection)->operations;

    while (operation != 0) {
        if (operation->wait != 0 && operation->type != OPERATION_SEARCH) {
            return 1;
        }
        operation = operation->next;
    }
    return 0;
}
