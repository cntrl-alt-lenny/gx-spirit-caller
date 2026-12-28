extern int SOCL_CalmDown(void);
extern int SOC_CleanUpSockets(void);

int DwcAp_TrySocketShutdown(void) {
    int r;

    if (SOCL_CalmDown() != 0) {
        return 0;
    }
    r = SOC_CleanUpSockets();
    if (r == 0 || r == -39) {
        return 1;
    }
    return 0;
}
