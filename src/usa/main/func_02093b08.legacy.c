extern int OS_DisableIrq(void);
extern void OS_Halt(void);

/* Stops for good: interrupts stay off, so nothing wakes the processor. Each region has its own file. */
void OS_HaltForever(void) {
    for (;;) {
        OS_DisableIrq();
        OS_Halt();
    }
}
