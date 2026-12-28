#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotLevel(int player, int slot);

/* The removable count caps the Level of face-up monsters with nonzero Level on either side. */
int Ov002_CanActivateRemoveMonstersByLevel(Ov002Effect *effect, Ov002Effect *previous) {
    int removable;
    int player, slot;

    if (!Ov002_CanRemoveFromGrave(effect->player, effect->player)) {
        goto no_target;
    }
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, 0x14a0) != 0) {
        removable = Ov002_CountMonsters(effect->player);
    } else {
        removable = Ov002_CountMonstersInGrave(effect->player);
    }
    if (removable == 0) {
        goto no_target;
    }
    for (player = 0; player < 2; player++) {
        Ov002Player *row = &DUEL.players[player & 1];

        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            int level = Ov002_GetSlotLevel(player, slot);

            if (row->slots[slot].card.id != 0 && row->slots[slot].faceUp != 0 && level != 0 &&
                    level <= removable) {
                return 2;
            }
        }
    }
no_target:
    return effect->category == 3 ? 0 : 3;
}
