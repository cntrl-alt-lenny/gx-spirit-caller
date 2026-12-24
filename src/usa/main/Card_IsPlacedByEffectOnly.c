int Card_IsPlacedByEffectOnly(int x) {
    switch (x) {
    case 0x1497:
    case 0x1498:
    case 0x1499:
    case 0x149a:
    case 0x17ad:
    case 0x17ae:
        return 1;
    }
    return 0;
}
