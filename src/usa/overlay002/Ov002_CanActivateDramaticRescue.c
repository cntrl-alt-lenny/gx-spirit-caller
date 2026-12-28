#include "../game/ov002_effect_steps.h"

/* The next free place in EFFECTS.extraTargets is in the low bits of this word. */
typedef struct {
    u32 index : 7;
    u32 unk7 : 25;
} ExtraTargetCursor;

extern u16 gOv002_ExtraTargets[]; /* EFFECTS.extraTargets */
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
extern int Card_IsAmazoness(int id);

/* Needs the summon from the hand to be possible, and the effect replied to must target an Amazoness
 * monster on the field. */
int Ov002_CanActivateDramaticRescue(Ov002Effect *effect, Ov002Effect *previous) {
    int i;

    if (!previous) {
        return 0;
    }
    gOv002_ExtraTargets[((ExtraTargetCursor *)EFFECTS.pad494)->index] = 0;
    if (!Ov002_CanActivateSummonFromHandList(effect, previous)) {
        return 0;
    }
    for (i = 0; i < previous->targetCount; i++) {
        int target = Ov002_GetTargetSlot(previous, i);
        unsigned int slot = (u8)((u16)target >> 8);

        if (slot <= LAST_MONSTER_SLOT) {
            int player = (u8)target;

            if (DUEL.players[player & 1].slots[slot].active) {
                if (Card_IsAmazoness(Ov002_GetSlotCardId(player, slot))) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
