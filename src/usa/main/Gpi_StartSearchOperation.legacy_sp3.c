#include "../game/buddy_service.h"

/* Connects to the search server for this request; it is sent when the connection stands. */
int Gpi_StartSearchOperation(GpConnection **connection, GpSearch *search, int wait,
                             GpCallbackFunction callback, void *user) {
    GpConnection *c = *connection;
    GpOperation *operation;
    int result;

    c->numSearches++;
    result = Gpi_AddOperation(connection, OPERATION_SEARCH, search, &operation, wait, callback,
                              user);
    if (result != 0) {
        return result;
    }
    result = Gpi_ConnectSearchServer(connection, operation);
    if (result != 0) {
        return result;
    }
    if (operation->wait != 0) {
        result = Gpi_ProcessConnection(connection, operation->id);
        if (result != 0) {
            return result;
        }
    }
    return GP_NO_ERROR;
}
