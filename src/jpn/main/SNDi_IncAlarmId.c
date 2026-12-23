/* SNDi_IncAlarmId: increment byte at +0x8 of row in 12-byte-strided array.
 * Uses mla to fuse row-address computation (stride 0xc, not power-of-2).
 */

extern char data_021a8140[];

void SNDi_IncAlarmId(int idx) {
    unsigned char *p = (unsigned char *)(data_021a8140 + idx * 0xc + 0x8);
    *p = (unsigned char)(*p + 1);
}
