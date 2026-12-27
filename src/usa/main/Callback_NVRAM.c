extern unsigned short data_0219d990; /* u16 */
extern int data_0219d994;

unsigned short Callback_NVRAM(int a0, int a1, int a2) {
    data_0219d990 = (unsigned short)(a1 & 0xff);
    data_0219d994 = 1;
    if (a2 != 0) {
        data_0219d990 = 0xff;
    }
    return data_0219d990;
}
