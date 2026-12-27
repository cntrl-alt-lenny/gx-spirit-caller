extern int PMi_SetLCDPower(int mode, int a1, int skip, int flag);

int PM_SetLCDPower(int power) {
    if (power != 1) {
        power = 0;
    }
    return PMi_SetLCDPower(power, 0, 0, 1);
}
