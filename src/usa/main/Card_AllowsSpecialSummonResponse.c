extern int Card_GetSpecialSummonOnlyKind(int a);

int Card_AllowsSpecialSummonResponse(int a) {
    switch (a) {
    case 0x1299:
    case 0x1488:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x164c:
    case 0x1806:
    case 0x18f6:
    case 0x18f9:
    case 0x1953:
    case 0x1954:
    case 0x196b:
    case 0x196c:
    case 0x196d:
    case 0x196e:
    case 0x19aa:
    case 0x19f7:
    case 0x19f8:
    case 0x1a6d:
    case 0x1a6e:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        return 1;
    }
    return Card_GetSpecialSummonOnlyKind(a) <= 2;
}
