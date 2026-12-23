/* Restart the console: wait until the other processor has confirmed the reset, load the program
 * again from the card, and jump to the restart code. */

/* Set by func_020938f8, an interrupt callback, while the loop below waits, so it must be read
 * again each time round. */
extern volatile unsigned short data_021a66f4;
extern void func_01ff8544(void);
extern void func_01ff8334(void);

void func_01ff8624(void) {
    while (!data_021a66f4) {}
    *(volatile unsigned short *)0x04000208 = 0;
    func_01ff8544();
    func_01ff8334();
}
