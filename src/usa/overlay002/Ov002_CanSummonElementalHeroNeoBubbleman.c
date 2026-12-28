#include "../game/ov002_summon.h"

enum { METAMORPHOSIS = 0x15a3 };

extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_HasRequiredSummonMonster(int player, int cardId);

int Ov002_CanSummonElementalHeroNeoBubbleman(int player, int cardId) {
    if (Ov002_CountInHand(player, METAMORPHOSIS) == 0) {
        return 0;
    }
    return Ov002_HasRequiredSummonMonster(player, cardId);
}
