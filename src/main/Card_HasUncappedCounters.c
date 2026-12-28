int Card_HasUncappedCounters(int x) {
    switch (x) {
    case 0x16fe:
    case 0x1837:
    case 0x18f8:
    case 0x1913:
    case 0x1962:
    case 0x19b2:
    case 0x19bf:
    case 0x1a8d:
        return 1;
    case 0x1a0c:
        return 1;
    default:
        return 0;
    }
}
