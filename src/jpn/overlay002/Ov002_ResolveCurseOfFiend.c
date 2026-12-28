#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

/* Tries to change the position of every monster, and sets bit 21 of the flags,
 * SLOT_POSITION_CHANGE_BLOCKED, where it did. Face-down monsters in defence position turn face
 * up. */
int Ov002_ResolveCurseOfFiend(Ov002Effect *effect) {
    int side, player, i;
    Ov002Slot *slot;
    char *cursor;

    if (effect->effectNegated) {
        return 0;
    }
    for (side = 0; side < 2; side++) {
        if (!side) {
            player = effect->player;
        } else {
            player = 1 - effect->player;
        }
        cursor = ROW_BYTES(player);
        slot = &CURSOR_SLOT(cursor);
        for (i = 0; i < MONSTER_SLOTS; i++, slot++, cursor += sizeof(Ov002Slot)) {
            if (slot->card.id != 0) {
                int toggleFace = 0;

                if (CURSOR_SLOT(cursor).battlePosition != 0 && CURSOR_SLOT(cursor).faceUp == 0) {
                    toggleFace = 1;
                }
                if (Ov002_TryChangePosition(effect, player, i, toggleFace, 1) != 0) {
                    Ov002_QueueSetSlotFlag(player, i, 21, 1);
                }
            }
        }
    }
    Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
