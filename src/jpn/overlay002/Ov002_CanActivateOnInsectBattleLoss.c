struct Ent {
    char _0[2];
    unsigned short f2;
    char _4[0x10];
    unsigned int f14lo9 : 9;
    unsigned int : 23;
};
extern char gOv002_Battle[];
extern char data_ov002_022cd364[];

int Ov002_CanActivateOnInsectBattleLoss(struct Ent *c) {
    int match;
    if (((unsigned)(c->f2 << 0x14) >> 0x1a) != 0x16)
        goto fail;
    if (*(unsigned int *)(gOv002_Battle + 0x70) == c->f14lo9)
        match = 1;
    else
        match = 0;
    return *(int *)(data_ov002_022cd364 + match * 0x38) == 0xa;
fail:
    return 0;
}
