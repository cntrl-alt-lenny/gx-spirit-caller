/* Ov002_CanActivateSummonAfterEnemyGraveEvent (ov002): bitfield-guard chain then a tail call.
 * Re-verified against the raw disassembly (not the prep draft): the final
 * guard is (idx9 & 1) != 1-flag0, NOT a separate "f23" bit -- it reuses
 * idx9 (the same field used for the table lookup), just unscaled and
 * masked to its own bit 0 (a 3-instruction lsl23/lsr23/and1 sequence,
 * distinct from the 2-instruction lsl23/lsr21 fused *4 scale used for the
 * table index). C-60 table family for the records lookup.
 */
#include "game/ov002_duel.h"

struct Obj {
    unsigned short u0;                                       /* +0x0 */
    unsigned short flag0 : 1, _r1 : 5, type6 : 6, _r2 : 4;    /* +0x2 */
    unsigned short u4;                                        /* +0x4 */
    char pad6[0x14 - 0x6];
    unsigned int idx9 : 9, f9 : 1, _r3 : 9, f19 : 4, _r4 : 9; /* +0x14 */
};

extern int Card_IsMonster(int id);
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);

int Ov002_CanActivateSummonAfterEnemyGraveEvent(struct Obj *card, struct Ov002Effect *arg1) {
    if (card->type6 != 0x16) {
        goto ret0;
    }
    if ((int)card->f9 != 1 - (int)card->flag0) {
        return 0;
    }
    if (card->f19 != 0xe) {
        return 0;
    }
    if (!Card_IsMonster(gOv002_Duel.records[card->idx9].id)) {
        return 0;
    }
    if ((int)(card->idx9 & 1) != 1 - (int)card->flag0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)card, arg1);

ret0:
    return 0;
}
