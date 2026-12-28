extern void Cartridge_SendFifoWord(int x);
extern void OS_HaltForever(void);

void CTRDG_TerminateForPulledOut(void) {
    Cartridge_SendFifoWord(2);
    OS_HaltForever();
}
