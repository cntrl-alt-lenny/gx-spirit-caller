#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int func_ov002_022812e8(int cardId);
extern int func_ov002_022813e0(int id);

int func_ov002_02281494(int id, int excludeConditional) {
    switch (id) {
    case DARK_NECROFEAR:
    case VAMPIRE_LORD:
    case EXODIA_NECROSS:
    case SACRED_PHOENIX_OF_NEPHTHYS:
        return excludeConditional == 0;
    case UMI:
    case BAD_REACTION_TO_SIMOCHI:
    case ROYAL_DECREE:
    case ROBBIN_GOBLIN:
    case SNATCH_STEAL:
    case MESSENGER_OF_PEACE:
    case GRAVITY_BIND:
    case DESTINY_BOARD:
    case HEART_OF_CLEAR_WATER:
    case A_LEGENDARY_OCEAN:
    case WAVE_MOTION_CANNON:
    case METAL_REFLECT_SLIME:
    case SKILL_DRAIN:
    case LEVEL_LIMIT_AREA_B:
    case MISTOBODY:
    case FUTURE_FUSION:
        return 1;
    }
    if (func_ov002_022812e8(id)) {
        return 1;
    }
    return func_ov002_022813e0(id) != 0;
}
