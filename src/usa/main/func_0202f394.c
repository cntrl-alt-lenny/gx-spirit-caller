/* func_0202f394: frameless-leaf const-compare -> switch defeats predication. */
int func_0202f394(int a0) {
    switch (a0) {
    case 0x1a53:
    case 0x1a5c:
        return 1;
    }
    return 0;
}
