/* TP_CheckError: `data->u16_34 & arg`. */

extern char data_021a82b4[];

unsigned int TP_CheckError(unsigned int mask) {
    return *(unsigned short *)(data_021a82b4 + 0x34) & mask;
}
