#include "game/ov002_areas.h"

enum { COLD_WAVE = 0x1407 };

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Card_IsPlacedByEffectOnly(int card);

int Ov002_IsSpellTrapSetBlocked(int cardId) {
    if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE) != 0) {
        return 1;
    }
    if (Ov002_IsCardProhibited(cardId, -1) != 0) {
        return 1;
    }
    return Card_IsPlacedByEffectOnly(cardId);
}
