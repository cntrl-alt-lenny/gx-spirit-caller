extern int OS_GetProcMode(void);
extern void OS_Sleep(unsigned int delay);
extern int gOwnIpAddress;
extern int gSOCLi_DhcpState;
extern int gSoclSavedIpAddress;

unsigned int SOCL_GetHostID(void) {
    int v = gOwnIpAddress;
    if (v != 0) {
        goto check_ece0;
    }
    if ((gSOCLi_DhcpState & 3) != 1) {
        goto done;
    }
    if (OS_GetProcMode() == 0x12) {
        goto done;
    }
    OS_Sleep(0xa);
    goto done;

check_ece0:
    if (gSoclSavedIpAddress == 0) {
        gSoclSavedIpAddress = v;
    }

done:
    return gOwnIpAddress;
}
