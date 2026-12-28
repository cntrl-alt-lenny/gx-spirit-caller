#include "../game/ov002_effect_steps.h"

extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);
extern void Ov002_QueueRemoveHandCardAndCheckPenalty(int player, int handIndex);

int Ov002_StartCardOfSanctity(Ov002Effect *effect) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    switch (EFFECTS.startState) {
    case 0: {
        int shift = effect->player << 4;
        Ov002_RemoveSlotsFromPlay(effect, ~(1 << (shift + effect->slot)) & (0xffff << shift), 0);
        EFFECTS.startState++;
        return 0;
    }
    case 1:
        if (DUEL.players[effect->player & 1].handCount != 0) {
            Ov002_QueueRemoveHandCardAndCheckPenalty(effect->player, 0);
            return 0;
        }
        EFFECTS.startState++;
        return 0;
    }
    return 1;
}
