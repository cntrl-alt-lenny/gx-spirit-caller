int Card_IsFusionSubstitute(int card) {
    if (card > 0x10b3) {
        goto block_1014;
    }
    if (card >= 0x10b3) {
        goto match;
    }
    if (card > 0x1013) {
        goto block_1004;
    }
    if (card != 0x1013) {
        goto nomatch;
    }
    goto match;

block_1004:
    if (card != 0x10a8) {
        goto nomatch;
    }
    goto match;

block_1014:
    if (card > 0x179c) {
        goto block_1034;
    }
    if (card >= 0x179c) {
        goto match;
    }
    if (card != 0x1228) {
        goto nomatch;
    }
    goto match;

block_1034:
    if (card > 0x1872) {
        goto nomatch;
    }
    if (card < 0x1870) {
        goto nomatch;
    }
    if (card != 0x1870 && card != 0x1871 && card != 0x1872) {
        goto nomatch;
    }

match:
    return 1;

nomatch:
    return 0;
}
