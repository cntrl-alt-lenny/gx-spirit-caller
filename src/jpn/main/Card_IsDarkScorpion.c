int Card_IsDarkScorpion(int id) {
    switch (id) {
    case 0x143f:
    case 0x1440:
    case 0x1531:
    case 0x161e:
    case 0x1656:
    case 0x1685:
    case 0x1686:
    case 0x169e:
    case 0x16a3:
        return 1;
    default:
        return 0;
    }
}
