int Card_AllowsFusionSubstitute(int x) {
    switch (x) {
    case 0x14b6:
    case 0x14c7:
    case 0x14da:
    case 0x157e:
    case 0x18fb:
    case 0x18fc:
    case 0x18fd:
    case 0x1936:
    case 0x1955:
    case 0x19d6:
    case 0x1a53:
    case 0x1ac8:
        return 0;
    default:
        return 1;
    }
}
