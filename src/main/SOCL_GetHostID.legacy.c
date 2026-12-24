extern int OS_GetProcMode(void);
extern void OS_Sleep(int param0);
extern int gOwnIpAddress;
extern int data_0219ece4;
extern int data_0219ece0;

int SOCL_GetHostID(void) {
    int v = gOwnIpAddress;
    if (v != 0) {
        goto check_ece0;
    }
    if ((data_0219ece4 & 3) != 1) {
        goto done;
    }
    if (OS_GetProcMode() == 0x12) {
        goto done;
    }
    OS_Sleep(0xa);
    goto done;

check_ece0:
    if (data_0219ece0 == 0) {
        data_0219ece0 = v;
    }

done:
    return gOwnIpAddress;
}
