extern int OS_DisableIrq(void);
extern void OS_Halt(void);

/* Stops for good: interrupts stay off, so nothing wakes the processor. The name is the address, so
 * each region has its own file. */
void func_02093b08(void) {
    for (;;) {
        OS_DisableIrq();
        OS_Halt();
    }
}
