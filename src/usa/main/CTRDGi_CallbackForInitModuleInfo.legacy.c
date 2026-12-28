extern void OS_HaltForever(void);
extern unsigned short gCtrdgInitState;

void CTRDGi_CallbackForInitModuleInfo(int unused, int x) {
    int masked = x & 0x3f;
    if (masked == 1) {
        gCtrdgInitState = 1;
        return;
    }
    OS_HaltForever();
}
