int Card_IsAncientGear(int x) {
    switch (x) {
    case 0x18ab:
    case 0x18ac:
    case 0x18ad:
    case 0x19aa:
    case 0x19ad:
    case 0x19ae:
    case 0x19b2:
    case 0x19bb:
    case 0x1ab9:
    case 0x1aba:
    case 0x1abb:
    case 0x1abc:
    case 0x1b14:
    case 0x1b15:
    case 0x1b17:
        return 1;
    }
    return 0;
}
