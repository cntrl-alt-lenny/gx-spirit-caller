/* TP_GetLatestIndexInAuto: read u16 at gTpWork+0xc. */

extern char gTpWork[];

unsigned int TP_GetLatestIndexInAuto(void) {
    return *(unsigned short *)(gTpWork + 0xc);
}
