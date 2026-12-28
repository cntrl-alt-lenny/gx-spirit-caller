/* DwcData_GetPlayerSlot: `data->ptr + idx * 0x30` (slot pointer). */

extern char *gDwcDataWork;
void *DwcData_GetPlayerSlot(int idx) {
    return gDwcDataWork + idx * 0x30;
}
