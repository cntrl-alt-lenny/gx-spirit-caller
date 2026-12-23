/* func_0207fdec: `data->ptr + idx * 0x30` (slot pointer); same shape
 * as func_020522f8 on a different state struct.
 */

extern char *data_021a17d4;

void *func_0207fdec(int idx) {
    return data_021a17d4 + idx * 0x30;
}
