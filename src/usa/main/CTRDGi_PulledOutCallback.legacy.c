extern int data_021a9868;
extern int (*data_021a986c)(int);
extern void CTRDG_TerminateForPulledOut(void), func_02093b08(void);

void CTRDGi_PulledOutCallback(int unused, int value) {
    int r;

    if ((value & 0x3f) == 0x11) {
        if (data_021a9868) {
            return;
        }
        r = 0;
        if (data_021a986c) {
            r = data_021a986c(0);
        }
        if (r) {
            CTRDG_TerminateForPulledOut();
        }
        data_021a9868 = 1;
        return;
    }
    func_02093b08();
}
