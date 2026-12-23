extern char *func_020aaec0(char *dst, const char *src, unsigned int n);
extern int func_ov004_021e78d0(void);
extern unsigned char data_ov004_02208fa8[];
extern char data_ov004_02293ad0[];

char *func_ov004_021e3b58(unsigned char *src)
{
    int idx;

    func_020aaec0(data_ov004_02293ad0, (const char *)src, 0x3f);
    if (src[5] == 'x') {
        return data_ov004_02293ad0;
    }
    idx = func_ov004_021e78d0();
    if (src[5] == 'y' && idx != 0) {
        return data_ov004_02293ad0;
    }
    data_ov004_02293ad0[5] = data_ov004_02208fa8[idx];
    return data_ov004_02293ad0;
}
