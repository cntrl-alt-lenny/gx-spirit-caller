#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

extern int Card_IsToken(int id);

int Ov002_FitsSlotTurnMonsterFaceDown(Ov002Effect *effect, unsigned player, int slot) {
    Ov002Slot *w = &SLOT(player, slot);
    u32 n = w->card.id;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (n == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Card_IsToken(n) != 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
