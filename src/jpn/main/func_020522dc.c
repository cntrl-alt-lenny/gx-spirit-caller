/* func_020522dc: indexed byte read at offset 0x1c of stride-0x30 record.
 * Sibling of DwcData_GetReceiveState; offset differs by 1.
 */

extern char *data_0219e30c;

unsigned char func_020522dc(int idx) {
    return *(unsigned char *)(data_0219e30c + idx * 0x30 + 0x1c);
}
