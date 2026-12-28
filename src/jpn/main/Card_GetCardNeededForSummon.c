int Card_GetCardNeededForSummon(int x) {
    switch (x) {
    case 0x164a: return 0x165c;
    case 0x164b: return 0x165d;
    case 0x164c: return 0x165e;
    case 0x164d: return 0x165f;
    case 0x164e: return 0x1660;
    case 0x164f: return 0x1661;
    default:     return 0;
    }
}
