#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);

int Ov002_AiChooseHandMonsterPosition(int player, int cardId, int faceUp, int defaultPosition) {
    int position = Ov002_AiGetCardPositionPreference(player, cardId, faceUp, 0);

    if (position != AI_UNDECIDED) {
        return position;
    }
    {
        int attack = Card_GetAttack(cardId);
        int defence = Card_GetDefence(cardId);
        position = Ov002_AiWeighBattlePosition(player, attack, defence);
        if (position != AI_UNDECIDED) {
            return position;
        }
        return defaultPosition;
    }
}
