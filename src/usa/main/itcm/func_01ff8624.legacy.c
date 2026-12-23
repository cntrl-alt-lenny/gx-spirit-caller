/* Restart the console: wait until the other processor has confirmed the reset, load the program
 * again from the card, and jump to the restart code. */

/* volatile because func_02093804 sets it while the loop below waits: func_02093848 registers that
 * callback for messages of the other processor, which arrive by interrupt. */
extern volatile unsigned short data_021a6614;
extern void func_01ff8544(void);
extern void func_01ff8334(void);

void func_01ff8624(void) {
    while (!data_021a6614) {}
    *(volatile unsigned short *)0x04000208 = 0;
    func_01ff8544();
    func_01ff8334();
}
