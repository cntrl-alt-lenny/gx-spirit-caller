#include <runtime/stdio.h>
#include "../game/buddy_service.h"

extern char gGpiTransferResultEmptyText[];    /* an empty string */
extern char gGpiTransferResultFormat[];    /* \version\%d\result\%d */

/* Sends a message of type 201 about a transfer: version 1, the result and a text, empty if null. */
int Gpi_SendTransferResult(GpConnection **connection, GpTransferId *transferId, GpPeer *peer,
                           int result, const char *text) {
    char keys[0x20];
    int error;

    if (text == 0) {
        text = gGpiTransferResultEmptyText;
    }

    error = Gpi_SendTransferHeader(connection, peer, 201, transferId);
    if (error != 0) {
        return error;
    }

    sprintf(keys, gGpiTransferResultFormat, 1, result);

    error = Gpi_SendPeerString(connection, peer, keys);
    if (error != 0) {
        return error;
    }

    error = Gpi_SendPeerPayload(connection, peer, text, -1);
    return error ? error : GP_NO_ERROR;
}
