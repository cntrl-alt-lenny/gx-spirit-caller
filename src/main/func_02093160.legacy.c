/* Tick count shared between this timer interrupt handler and normal code. */
extern volatile unsigned long long data_021a66c8;
extern int data_021a66c4;
extern void func_02090690(int, void (*)(void), int);

void func_02093160(void) {
    data_021a66c8++;
    if (data_021a66c4) {
        *(volatile unsigned short *)0x04000102 = 0;
        *(volatile unsigned short *)0x04000100 = 0;
        *(volatile unsigned short *)0x04000102 = 0xc1;
        data_021a66c4 = 0;
    }
    func_02090690(0, func_02093160, 0);
}
