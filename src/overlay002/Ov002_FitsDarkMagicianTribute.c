extern char data_ov002_022cf1a4[];

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_IsZoneUsable(int side, int slot);

struct Obj0bf0 {
    char _pad0[2];
    unsigned short b0 : 1;
};

/* Ov002_FitsDarkMagicianTribute: guard chain gated by obj->b0 (bit0 of the halfword
 * at +0x2) matching arg1 (the "player" argument), with one extra table
 * check that only runs when arg1 differs from obj->b0.
 */
int Ov002_FitsDarkMagicianTribute(void *r0arg, int arg1, int arg2) {
    struct Obj0bf0 *obj = r0arg;

    if (obj->b0 != arg1) {
        return 0;
    }
    if (Card_HasSameName(Ov002_GetSlotCardId(arg1, arg2), 0xfc9) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(obj->b0, arg1, arg2) == 0) {
        return 0;
    }

    if (arg1 != obj->b0) {
        if (*(unsigned short *)(data_ov002_022cf1a4 + (arg1 & 1) * 0x868 + arg2 * 20) == 0) {
            return 0;
        }
    }

    if (Ov002_CountFreeMonsterZones(obj->b0) == 0) {
        if (obj->b0 != arg1) {
            return 0;
        }
        if (Ov002_IsZoneUsable(arg1, arg2) == 0) {
            return 0;
        }
    }

    return 1;
}
