/* The original reads the saved IRQ mask from r0. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int unused0);
extern unsigned int func_020904c0(unsigned int value);
extern unsigned int func_0209053c(unsigned int mask);
extern void func_020906cc(unsigned int mask, void (*handler)(void));
extern void func_02096140(void);
extern unsigned short data_021a81a4;
extern void (*data_021a81a8[])(int, unsigned int, int);
typedef struct { char pad[0x388]; int flags; } Kernel;
void func_020963ac(void) {
    int irq = OS_DisableIrq();
    int i;
    if (data_021a81a4 == 0) {
        data_021a81a4 = 1;
        int *block = (int *)0x027ffc00;
        block[226] = 0;
        for (i = 0; i < 32; i++) data_021a81a8[i] = 0;
        *(volatile unsigned short *)0x04000184 = 0xc408;
        func_020904c0(0x40000);
        func_020906cc(0x40000, func_02096140);
        func_0209053c(0x40000);
        for (i = 0; ; i++) {
            int timeout;
            int value = *(volatile unsigned short *)0x04000180 & 15;
            *(volatile unsigned short *)0x04000180 = value << 8;
            if (value == 0 && i > 4) break;
            timeout = 1000;
            while ((*(volatile unsigned short *)0x04000180 & 15) == value) {
                if (timeout <= 0) {
                    i = 0;
                    break;
                }
                timeout--;
            }
        }
    }
    OS_RestoreIrq(irq);
}

