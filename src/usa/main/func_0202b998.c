extern unsigned char data_02105ae0[];
extern int func_0202b060(int);

unsigned char func_0202b998(int arg0) {
    int i = func_0202b060(arg0);
    if (i % 2 == 0) {
        return data_02105ae0[i / 2] & 0xf;
    }
    return (data_02105ae0[i / 2] & 0xf0) >> 4;
}
