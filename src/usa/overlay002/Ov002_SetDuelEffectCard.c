#include "../game/ov002_animation.h"

int Ov002_SetDuelEffectCard(Ov002Animation *effects, int cardId) {
    effects->cardId = cardId;
    return 1;
}
