#include "../game/profile_text.h"
#include "../game/buddy_service.h"

/* One step of the connection. With an operation id it also waits until the server is connected. */
int Gpi_ProcessConnection(GpConnection **connection, int operationId) {
    GpConnection *c = *connection;
    int result = GP_NO_ERROR;
    GpOperation *operation;
    int again;
    int callbackResult;

    if ((unsigned int)c->connectState > GPI_DISCONNECTED) {
        Assert_Fail(gGpiConnectStateAssertText, gGpiFileName, 0, 0x1b5);
    }
    if (c->connectState == GPI_CONNECTING) {
        do {
            result = Gpi_PollServerConnect(connection);
            again = result == GP_NO_ERROR && operationId != 0 && c->connectState == GPI_CONNECTING;
            if (again) {
                Gs_Sleep(10);
            }
        } while (again);
        if (result != GP_NO_ERROR) {
            if (Gpi_FindOperation(connection, &operation, 1)) {
                operation->result = GP_SERVER_ERROR;
            } else {
                Assert_Fail(gGpiProcessConnectionAssertText, gGpiFileName, 0, 0x1db);
            }
        }
    }
    if (c->connectState == GPI_NEGOTIATING || c->connectState == GPI_CONNECTED) {
        if (result == GP_NO_ERROR) {
            result = Gpi_ProcessServerMessages(connection);
        }
        if (result == GP_NO_ERROR) {
            result = Gpi_UpdatePeers(connection);
        }
    }
    if (result == GP_NO_ERROR) {
        result = Gpi_ProcessSearches(connection);
    }
    operation = c->operations;
    while (operation != 0) {
        if (operation->result == GP_NO_ERROR) {
            operation = operation->next;
        } else {
            GpOperation *failed;

            Gpi_QueueOperationResult(connection, operation);
            failed = operation;
            operation = operation->next;
            Gpi_RemoveOperation(connection, failed);
        }
    }
    callbackResult = Gpi_DispatchCallbacks(connection, operationId);
    if (callbackResult != GP_NO_ERROR) {
        return callbackResult;
    }
    if (c->hadFatalError != 0) {
        Gpi_Disconnect(connection, 0);
    }
    return result;
}
