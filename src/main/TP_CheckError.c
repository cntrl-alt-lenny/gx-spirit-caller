/* TP_CheckError: `data->u16_34 & arg`. */

extern char data_021a8394[];
unsigned int TP_CheckError(unsigned int arg) {
    return *(unsigned short *)(data_021a8394 + 0x34) & arg;
}
