extern int DwcAp_TrySocketShutdown(void);
extern int DwcAp_StepWirelessShutdown(void);
extern void DwcNetCheck_StopWorker(void);
extern void DwcNetCheck_FreeResources(void);

int DwcAp_AdvanceShutdown(unsigned char *p) {
    int r;
    if (*p <= 10) {
        r = DwcAp_StepWirelessShutdown();
        if (r == 1) {
            *p = 0;
            return 1;
        }
        if (r == -1) {
            *p = 18;
            return 1;
        }
    } else if (*p == 14) {
        DwcNetCheck_StopWorker();
        DwcNetCheck_FreeResources();
        *p = 12;
    } else if (*p < 18) {
        if (DwcAp_TrySocketShutdown() == 1) {
            *p = 10;
        }
    }
    return 0;
}
