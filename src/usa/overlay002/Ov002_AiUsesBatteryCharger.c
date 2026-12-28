#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_AiHasCardInHandOrField(int player, int cardId);

int Ov002_AiUsesBatteryCharger(Ov002Effect *effect) {
    if (Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0)) {
        return Ov002_AiHasCardInHandOrField(effect->player, INFERNO_RECKLESS_SUMMON) > 0;
    }
    return 0;
}
