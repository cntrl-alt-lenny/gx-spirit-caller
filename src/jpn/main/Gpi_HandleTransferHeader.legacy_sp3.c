#include <runtime/stdio.h>
#include "../game/buddy_service.h"

extern char gGpiTransferKey[];    /* \xfer\ */
extern char gGpiTransferIdFormat[];    /* %d %u %u */

/* Reply with result 2 only when all three transfer ID fields are present. */
int Gpi_HandleTransferHeader(GpConnection **connection, GpPeer *peer, int type, char *headers,
                             char *text, int length) {
    char value[64];
    GpTransferId transferId;
    int count;

    count = Gpi_CopyCommandValue(headers, gGpiTransferKey, value, sizeof(value));
    if (count == 0) {
        return count;
    }
    count = sscanf(value, gGpiTransferIdFormat, &transferId.unk0, &transferId.unk4, &transferId.unk8);
    if (count != 3) {
        return count;
    }
    return Gpi_SendTransferResult(connection, &transferId, peer, 2, 0);
}
