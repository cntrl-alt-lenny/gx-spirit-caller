#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsSlotDestroyOpposingMonsters(Ov002Effect *effect, int player, int slot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CountSlotsWhereExcept(void *effect, Ov002SlotTest test, int exceptLocation);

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
    if (Ov002_SlotMatchesCardId(player, slot, 0x1686) == 0) {
        return 0;
    }
    if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
        return 0;
    }
    return Ov002_CountSlotsWhereExcept(effect, Ov002_FitsSlotDestroyOpposingMonsters, -1) != 0;
}
