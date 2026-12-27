#include "game/ov002_areas.h"

/* Ov002_CanSpecialSummonExceptSource: gate check — arg0 is a player index, arg1 an
 * "in-progress" card/state ID. Bails to 0 as soon as any of the guard
 * checks fails; the final check's polarity flips (return 1 on success).
 * Several checks are skipped when arg1 already equals the literal ID
 * being tested (the leftover register from the comparison becomes the
 * 3rd call argument, so the "skip" path and the "call" path share one
 * literal-pool load).
 */

extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf1a8[];
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

int Ov002_CanSpecialSummonExceptSource(int arg0, int arg1) {
    if (*(int *)(data_ov002_022ce1a8 + 0x5c8) != 0) {
        return 0;
    }
    if ((*(unsigned int *)(data_ov002_022cf1a8 + (arg0 & 1) * 0x868) >> 22) & 1) {
        return 0;
    }

    if (arg1 != 0x13ff) {
        if (Ov002_CountActiveCardsOf(arg0, 0x13ff, -1) != 0) {
            return 0;
        }
    }
    if (arg1 != 0x12d2) {
        if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x12d2) != 0) {
            return 0;
        }
    }
    if (arg1 != 0x12de) {
        if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x12de) != 0) {
            return 0;
        }
    }
    if (arg1 != 0x1710) {
        if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1710) != 0) {
            return 0;
        }
    }
    if (arg1 != 0x1973) {
        if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1973) != 0) {
            return 0;
        }
    }

    if (Ov002_CountActiveCards(0x147f) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x12b1) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x1ae1) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(1 - arg0, 0x1ae8, -1) != 0) {
        return 0;
    }
    if (Ov002_SlotHasCurrentTurnEffect(arg0, PLAYER_EFFECTS, 0x15ad) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(arg0, PLAYER_EFFECTS, 0x1679, 1) != 0) {
        return 0;
    }

    return Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1a29) == 0;
}
