/* Card_IsVehicroid: frameless-leaf const-compare -> switch defeats predication. */
int Card_IsVehicroid(int a0) {
    switch (a0) {
    case 0x1a53:
    case 0x1a5c:
        return 1;
    }
    return 0;
}
