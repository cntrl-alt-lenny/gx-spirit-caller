/* TP_GetLatestIndexInAuto: read u16 at data_021a82b4+0xc. */

extern char data_021a82b4[];

unsigned int TP_GetLatestIndexInAuto(void) {
    return *(unsigned short *)(data_021a82b4 + 0xc);
}
