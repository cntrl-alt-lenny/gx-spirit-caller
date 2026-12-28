#include <runtime/stdio.h>
#include "../game/buddy_service.h"

extern char gGpiPeerFileName[];
extern char gGpiTransferIdAssertText[];
extern char gGpiTransferHeaderFormat[];    /* \m\%d\xfer\%d %u %u */

/* Sends the beginning of a message about a transfer; the caller sends the rest. */
int Gpi_SendTransferHeader(GpConnection **connection, GpPeer *peer, int type,
                           GpTransferId *transferId) {
    char header[64];
    unsigned int second = transferId->unk4;
    int first = transferId->unk0;
    unsigned int third = transferId->unk8;

    /* The original reads the members before this check. */
    if (transferId == 0) {
        Assert_Fail(gGpiTransferIdAssertText, gGpiPeerFileName, 0, 0x376);
    }

    sprintf(header, gGpiTransferHeaderFormat, type, first, second, third);
    return Gpi_SendPeerString(connection, peer, header);
}
