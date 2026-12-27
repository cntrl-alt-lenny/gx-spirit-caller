/* DwcData_GetPlayerSlot: `data->ptr + idx * 0x30` (slot pointer). */

extern char *data_0219e30c;
void *DwcData_GetPlayerSlot(int idx) {
    return data_0219e30c + idx * 0x30;
}
