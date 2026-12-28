int Card_IsGuardian(int card) {
    switch (card) {
    case 0xffe:
    case 0x111c:
    case 0x11a7:
    case 0x1266:
    case 0x1452:
    case 0x152e:
    case 0x164a:
    case 0x164b:
    case 0x164c:
    case 0x164d:
    case 0x164e:
    case 0x164f:
    case 0x170b:
    case 0x18b0:
    case 0x18ba:
        return 1;
    }
    return 0;
}
