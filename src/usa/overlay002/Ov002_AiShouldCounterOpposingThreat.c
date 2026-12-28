#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSpellTrapThreatClass(Ov002Effect *effect);
extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

int Ov002_AiShouldCounterOpposingThreat(Ov002Effect *effect, Ov002Effect *previous) {
    if (!previous) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    switch (Ov002_GetSpellTrapThreatClass(previous)) {
    case 1:
    case 2:
        if (previous->targetCount == 1) {
            int target = Ov002_GetTargetSlot(previous, 0);
            u8 side = target;
            u16 packed = target;
            int area = (packed >> 8) & 0xff;
            unsigned int id = DUEL.players[side & 1].slots[area].card.id;
            switch (id) {
            case BLACK_PENDANT:
            case MAGIC_JAMMER:
            case SEVEN_TOOLS_OF_THE_BANDIT:
            case 0x1435:
            case THE_DRAGONS_BEAD:
            case SPELL_SHIELD_TYPE_8:
                return 0;
            }
        }
        return 1;
    case 4:
    case 6: {
        int count = Ov002_CountFittingSlotsOf(previous, effect->player);
        return count - Ov002_EffectStillFitsSlot(previous, effect->player, effect->slot) > 0;
    }
    default:
        return 1;
    }
}
