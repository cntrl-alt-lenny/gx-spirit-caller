extern int OS_DisableIrq(void);
extern void OS_Halt(void);

/* Stops for good: interrupts stay off, so nothing wakes the processor. */
void func_02093bfc(void) {
    for (;;) {
        OS_DisableIrq();
        OS_Halt();
    }
}
