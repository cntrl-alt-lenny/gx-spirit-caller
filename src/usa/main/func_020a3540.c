/* func_020a3540: returns 1 iff `data_021a9818.p->byte_50d == 1`. */

extern unsigned char *data_021a9818;

int func_020a3540(void) {
    return data_021a9818[0x50d] == 1;
}
