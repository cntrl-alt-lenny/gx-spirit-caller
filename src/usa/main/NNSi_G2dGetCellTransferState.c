/* NNSi_G2dGetCellTransferState: `data->ptr + idx * 0x30` (slot pointer); same shape
 * as func_020522f8 on a different state struct.
 */

extern char *data_021a17d4;

void *NNSi_G2dGetCellTransferState(int idx) {
    return data_021a17d4 + idx * 0x30;
}
