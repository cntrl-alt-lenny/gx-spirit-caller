typedef unsigned short u16;

struct F2Cat {
    u16 _lo : 12;
    u16 cat : 2;
};

struct F2Bit0 {
    u16 bit0 : 1;
};

struct F2Bit14 {
    u16 _lo : 14;
    u16 bit14 : 1;
};

extern int Ov002_TargetsOneMonsterSlot(void *b);
extern int Card_GetType(int id);
extern int func_ov002_021c1e10(void *card, int side, int slot);
extern int Ov002_IsAlternateEffectTarget(void *b, int player, int idx);

int Ov002_CanActivateFairysHandMirror(void *a, void *b) {
    struct F2Cat *b_cat;
    int i, j;

    if (b == 0) {
        return 0;
    }

    b_cat = (struct F2Cat *)((char *)b + 2);
    if (b_cat->cat != 0) {
        return 0;
    }

    if (Ov002_TargetsOneMonsterSlot(b) == 0) {
        goto fail;
    }

    {
        struct F2Bit14 *b_f2_14 = (struct F2Bit14 *)((char *)b + 2);
        struct F2Bit0 *b_f2_0 = (struct F2Bit0 *)((char *)b + 2);
        struct F2Bit0 *a_f2_0 = (struct F2Bit0 *)((char *)a + 2);
        int lhs = 1 - a_f2_0->bit0;
        int rhs = b_f2_0->bit0 ^ b_f2_14->bit14;
        if (lhs != rhs) {
            goto fail;
        }
    }

    if (Card_GetType(*(u16 *)b) != 0x16) {
        goto fail;
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (func_ov002_021c1e10(a, i, j) != 0) {
                if (Ov002_IsAlternateEffectTarget(b, i, j) != 0) {
                    return 1;
                }
            }
        }
    }

fail:
    return 0;
}
