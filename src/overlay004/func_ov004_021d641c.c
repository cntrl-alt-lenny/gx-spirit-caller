extern int func_02052cdc(void *a, void *b);

extern struct {
    char pad0[0x3d28];
    char records[0x13b0];
} data_ov004_0220b500;

int func_ov004_021d641c(void) {
    int i;
    char *p = data_ov004_0220b500.records;
    char *base = (char *)&data_ov004_0220b500;
    for (i = 0; i < 60; i++, p += 0x54) {
        if (func_02052cdc(base + 0x3cd4, p)) {
            return i;
        }
    }
    return -1;
}
