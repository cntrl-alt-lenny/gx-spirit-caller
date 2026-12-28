#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotDefense(int player, int slot);

/* A face-up opposing monster has more ATK than the highest ATK or DEF on the own side. */
int Ov002_AiRepliesWithTwoProngedAttack(Ov002Effect *effect) {
    int offset;                     /* of the slot: only matches with its own variable */
    int slot;
    int highest = 0;
    int i;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (highest <= Ov002_GetSlotAttack(effect->player, i)) {
            highest = Ov002_GetSlotAttack(effect->player, i);
        }
        if (highest <= Ov002_GetSlotDefense(effect->player, i)) {
            highest = Ov002_GetSlotDefense(effect->player, i);
        }
    }
    for (slot = 0, offset = 0; slot < MONSTER_SLOTS; slot++, offset += sizeof(Ov002Slot)) {
        if (CURSOR_SLOT(ROW_BYTES(1 - effect->player) + offset).faceUp != 0) {
            if (Ov002_GetSlotAttack(1 - effect->player, slot) > highest) {
                return 1;
            }
        }
    }
    return 0;
}
