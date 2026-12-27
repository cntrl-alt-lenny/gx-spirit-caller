/* DwcData_GetReceiveState: indexed byte read at offset 0x1d of stride-0x30 record.
 *
 * Same `data_0219e30c.p` chain as NNSi_G2dGetCellTransferState (slot pointer);
 * here we read the byte at +0x1d of the slot.
 */

extern char *data_0219e30c;

unsigned char DwcData_GetReceiveState(int idx) {
    return *(unsigned char *)(data_0219e30c + idx * 0x30 + 0x1d);
}
