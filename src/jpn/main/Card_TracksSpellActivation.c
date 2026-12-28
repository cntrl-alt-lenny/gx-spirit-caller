int Card_TracksSpellActivation(int x) {
    switch (x) {
    case 0x1610:
    case 0x1611:
    case 0x1615:
    case 0x161a:
    case 0x1695:
    case 0x16de:
    case 0x186a:
    case 0x1983:
        return 1;
    default:
        return 0;
    }
}
