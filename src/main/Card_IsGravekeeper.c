int Card_IsGravekeeper(int x) {
    switch (x) {
    case 0x131d:
    case 0x1585:
    case 0x1586:
    case 0x1587:
    case 0x1588:
    case 0x1589:
    case 0x158a:
    case 0x158b:
    case 0x158c:
    case 0x158d:
        return 1;
    }
    return 0;
}
