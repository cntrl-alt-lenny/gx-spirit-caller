#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountInHandAtOrAboveLevel(int player, int level);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiUsesFiendsSanctuary(Ov002Effect *effect) {
    if (Ov002_CountMonsters(effect->player) >= 2) {
        if (Ov002_CountInHand(effect->player, RAVIEL_LORD_OF_PHANTASMS) != 0) {
            return 1;
        }
    }
    int flags = *(int *)(gOv002_Duel_PlayerFlags + (effect->player & 1) * (int)sizeof(Ov002Player));

    if ((((unsigned int)flags >> 17) & 1) == 0) {
        if (Ov002_CountInHandAtOrAboveLevel(effect->player, 5) != 0) {
            return 1;
        }
    }
    return Ov002_AiCompareBoards(effect->player) < 0;
}
