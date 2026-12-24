extern unsigned char data_02105bc0[];
extern int func_0202b0b4(int);

unsigned char func_0202b9ec(int arg0) {
    int i = func_0202b0b4(arg0);
    if (i % 2 == 0) {
        return data_02105bc0[i / 2] & 0xf;
    }
    return (data_02105bc0[i / 2] & 0xf0) >> 4;
}
