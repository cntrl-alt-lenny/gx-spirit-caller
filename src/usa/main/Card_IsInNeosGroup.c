int Card_IsInNeosGroup(int card) {
    switch (card) {
    case 0x19fd:
    case 0x1a6d:
    case 0x1a6e:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        return 1;
    default:
        return 0;
    }
}
