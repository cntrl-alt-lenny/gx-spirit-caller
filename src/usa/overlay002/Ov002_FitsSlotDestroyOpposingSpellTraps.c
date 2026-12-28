#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTrapMonster(int player, int slot);

/* An opposing card in a Spell/Trap or field zone, or a Trap Monster, that passes
 * Ov002_CanEffectDestroySlot. */
int Ov002_FitsSlotDestroyOpposingSpellTraps(Ov002Effect *effect, int player, int slot) {
    if (player == effect->player) {
        return 0;
    }
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
