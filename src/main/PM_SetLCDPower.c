extern int PMi_SetLCDPower(int a0, int a1, int a2, int a3);

int PM_SetLCDPower(int arg0) {
    if (arg0 != 1) arg0 = 0;
    return PMi_SetLCDPower(arg0, 0, 0, 1);
}
