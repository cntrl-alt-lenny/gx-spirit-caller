int Card_IsResponseTargetFor12DA(int x) {
    switch (x) {
    case 0x10f8:
    case 0x10f9:
    case 0x10fa:
    case 0x10fb:
    case 0x10fc:
    case 0x10fd:
    case 0x10fe:
    case 0x10ff:
    case 0x1100:
    case 0x12cc:
    case 0x12ce:
    case 0x12e8:
    case 0x12e9:
    case 0x12ec:
    case 0x12f0:
    case 0x12fa:
    case 0x1307:
    case 0x1324:
    case 0x1325:
    case 0x132b:
    case 0x1804:
        return 1;
    default:
        return 0;
    }
}
