#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);

int Ov002_CanActivateRespondBySpellTrapIcon(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->category != 0) {
        return 0;
    }
    switch (effect->id) {
    case WORLD_SUPPRESSION:
        if (Card_GetType(previous->id) == CARD_TYPE_SPELL && Card_GetIcon(previous->id) == 2) {
            return 1;
        }
        return 0;
    case MYSTIC_PROBE:
        if (Card_GetType(previous->id) == CARD_TYPE_SPELL && Card_GetIcon(previous->id) == 4) {
            return 1;
        }
        return 0;
    case METAL_DETECTOR:
        if (Card_GetType(previous->id) == CARD_TYPE_TRAP && Card_GetIcon(previous->id) == 4) {
            return 1;
        }
        return 0;
    }
    return 0;
}
