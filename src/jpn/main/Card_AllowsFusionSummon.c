int Card_AllowsFusionSummon(int a0) {
    switch (a0) {
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x1953:
    case 0x1954:
    case 0x1a6d:
    case 0x1a6e:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        return 0;
    }
    return 1;
}
