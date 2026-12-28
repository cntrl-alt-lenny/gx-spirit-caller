/* DwcData_GetSendState: indexed byte read at offset 0x1c of stride-0x30 record.
 * Sibling of DwcData_GetReceiveState; offset differs by 1.
 */

extern char *gDwcDataWork;

unsigned char DwcData_GetSendState(int idx) {
    return *(unsigned char *)(gDwcDataWork + idx * 0x30 + 0x1c);
}
