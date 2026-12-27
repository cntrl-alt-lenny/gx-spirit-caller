extern volatile unsigned short data_021a66f4;    /* OSi_DoResetSystem waits for it */
extern void func_02093bfc(void);

void OSi_CommonCallback(int a, unsigned int b) {
    if ((((b & 0x7f00) << 8) >> 16) == 0x10) {
        data_021a66f4 = 1;
        return;
    }
    func_02093bfc();
}
