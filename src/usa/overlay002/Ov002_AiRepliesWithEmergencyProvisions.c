#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);

int Ov002_AiRepliesWithEmergencyProvisions(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player && previous->slot >= 5 && previous->slot < FIELD_SLOT) {
        Ov002CardWord *s = &DUEL.players[previous->player & 1].slots[previous->slot].card;
        if (s->index * 2 + s->player == previous->copy && Card_IsMonster(previous->id) == 0 &&
                Card_GetIcon(previous->id) != 3 && Card_GetIcon(previous->id) != 4) {
            switch (previous->id) {
            case SWORDS_OF_REVEALING_LIGHT:
            case KUNAI_WITH_CHAIN:
            case METALMORPH:
            case NIGHTMARE_S_STEELCAGE:
            case BLAST_WITH_CHAIN:
            case DIFFERENT_DIMENSION_CAPSULE:
                return 0;
            default:
                return 1;
            }
        }
    }
    return 0;
}
