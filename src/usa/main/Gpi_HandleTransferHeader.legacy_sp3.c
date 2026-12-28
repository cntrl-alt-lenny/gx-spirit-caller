#include <runtime/stdio.h>
#include "../game/buddy_service.h"

extern char gGpiTransferKey[];    /* \xfer\ */
extern char gGpiTransferIdFormat[];    /* %d %u %u */

/* A message of types 200 to 208: reads the id of the transfer and answers with result 2. type, text
 * and length are not used. */
int Gpi_HandleTransferHeader(GpConnection **connection, GpPeer *peer, int type, char *headers,
                             char *text, int length) {
    char value[0x40];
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
