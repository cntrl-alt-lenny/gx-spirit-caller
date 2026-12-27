extern volatile unsigned short data_021a6614;    /* OSi_DoResetSystem waits for it */
extern void func_02093b08(void);

void OSi_CommonCallback(int a, unsigned int b) {
    if ((((b & 0x7f00) << 8) >> 16) == 0x10) {
        data_021a6614 = 1;
        return;
    }
    func_02093b08();
}
