int Ov002_IsSummonResponseCard(int a) {
    switch (a) {
    case 0x12fd:
    case 0x1300:
    case 0x1517:
    case 0x1932:
    case 0x1a38:
    case 0x1b06:
        return 1;
    default:
        return 0;
    }
}
