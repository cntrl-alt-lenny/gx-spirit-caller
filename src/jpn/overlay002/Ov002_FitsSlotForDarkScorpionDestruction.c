#include "game/card_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_target_monster.h"

int Ov002_FitsSlotForDarkScorpionDestruction(Ov002Effect *effect, int player, int slot) {
    if (effect->startOK) {
        return Ov002_FitsSlotDestroyOpposingMonsters(effect, player, slot);
    }
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov002_SlotMatchesCardName(player, slot, DARK_SCORPION_MEANAE_THE_THORN) == 0) {
        return 0;
    }
    if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
        return 0;
    }
    return Ov002_CountSlotsWhereExcept(effect, Ov002_FitsSlotDestroyOpposingMonsters, -1) != 0;
}
