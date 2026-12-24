int Card_IsAmazoness(int arg0) {
    switch (arg0) {
    case 0x143e:
    case 0x144b:
    case 0x14a4:
    case 0x14a6:
    case 0x14ab:
    case 0x14af:
    case 0x14b0:
    case 0x160d:
    case 0x160e:
    case 0x160f:
        return 1;
    default:
        return 0;
    }
}
