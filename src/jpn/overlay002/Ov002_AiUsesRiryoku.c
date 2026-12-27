#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountMonstersWithFilters(unsigned int side, unsigned int, unsigned int);

int Ov002_AiUsesRiryoku(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player)) {
        return Ov002_CountMonstersWithFilters(effect->player, 1, 1) > 0;
    }
    return 0;
}
