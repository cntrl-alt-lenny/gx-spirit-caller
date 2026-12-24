int Card_GetLvFamily(int id) {
    switch (id) {
    case 0x17d1:
    case 0x1822:
    case 0x185e:
    case 0x18af:
        return 1;
    case 0x17d2:
    case 0x17d3:
    case 0x17d4:
        return 2;
    case 0x17d5:
    case 0x17d6:
        return 3;
    case 0x17d7:
    case 0x17d8:
    case 0x1823:
        return 4;
    case 0x17d9:
    case 0x17da:
    case 0x17db:
    case 0x198c:
        return 5;
    case 0x1812:
    case 0x1814:
    case 0x1816:
        return 6;
    case 0x1817:
    case 0x181a:
        return 7;
    case 0x1906:
        return 8;
    case 0x1ad6:
    case 0x1ad7:
    case 0x1ad8:
        return 9;
    case 0x1adc:
    case 0x1add:
    case 0x1ade:
        return 10;
    default:
        return 0;
    }
}
