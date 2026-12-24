int Card_IsDestinyHero(int a0) {
    switch (a0) {
    case 0x1a02:
    case 0x1a03:
    case 0x1a04:
    case 0x1a05:
    case 0x1a60:
    case 0x1a61:
    case 0x1a62:
    case 0x1a63:
    case 0x1a64:
    case 0x1a65:
    case 0x1b25:
        return 1;
    }
    return 0;
}
