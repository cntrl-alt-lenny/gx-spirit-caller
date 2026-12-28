#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotSpellCounterCount(int player, int idx);
extern int Ov002_GetUncappedSlotCounterCount(int player, int slot);
extern int Ov002_CountMagicReflectorCounters(int a, int b);
extern int Ov002_CountCounters1A90(int a, int b);
extern int Ov002_CountCounters1439(int a, int b);

int Ov002_FitsSlotCounterCleaner(Ov002Effect *effect, int player, int idx) {
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0)
        return 0;
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0)
        return 0;
    if (Ov002_GetSlotSpellCounterCount(player, idx) != 0)
        return 1;
    if (Ov002_GetUncappedSlotCounterCount(player, idx) != 0)
        return 1;
    if (Ov002_CountMagicReflectorCounters(player, idx) != 0)
        return 1;
    if (Ov002_CountCounters1A90(player, idx) != 0)
        return 1;
    if (Ov002_CountCounters1439(player, idx) != 0)
        return 1;
    return 0;
}
