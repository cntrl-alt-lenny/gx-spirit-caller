int Card_HasToonName(int x) {
    switch (x) {
    case 0x1123:
    case 0x127d:
    case 0x127e:
    case 0x127f:
    case 0x12a5:
    case 0x12be:
    case 0x154a:
    case 0x1561:
    case 0x1562:
    case 0x1563:
    case 0x1564:
    case 0x1565:
    case 0x1566:
        return 1;
    }
    return 0;
}
