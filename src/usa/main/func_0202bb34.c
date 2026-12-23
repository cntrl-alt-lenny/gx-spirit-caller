extern int data_020b4674;
extern unsigned char data_02104e6c[];

void func_0202bb34(void) {
    int i;
    int n = data_020b4674;
    for (i = 0; i < n; i++) {
        data_02104e6c[0xf6c + i] &= ~8;
    }
}
