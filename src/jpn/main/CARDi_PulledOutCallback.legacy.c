extern int data_021a8c40;
extern int (*data_021a8c44)(void);
extern void func_02093b08(void);
extern void CARD_TerminateForPulledOut(void);

void CARDi_PulledOutCallback(int a0, int cmd, int a2) {
    int r;
    if ((cmd & 0x3f) == 0x11) {
        if (data_021a8c40 != 0) {
            return;
        }
        r = 1;
        data_021a8c40 = 1;
        if (data_021a8c44 != 0) {
            r = data_021a8c44();
        }
        if (r == 0) {
            return;
        }
        CARD_TerminateForPulledOut();
        return;
    }
    func_02093b08();
}
