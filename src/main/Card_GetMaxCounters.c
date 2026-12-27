int Card_GetMaxCounters(int card) {
    switch (card) {
    case 0x128e: return 1;
    case 0x1610: return 3;
    case 0x1611: return 3;
    case 0x1615: return 0xff;
    case 0x1617: return 1;
    case 0x161a: return 3;
    case 0x1624: return 0xff;
    case 0x1695: return 0xff;
    case 0x16de: return 0xff;
    case 0x186a: return 0xff;
    case 0x1817: return 5;
    case 0x1983: return 0xff;
    default: return 0;
    }
}
