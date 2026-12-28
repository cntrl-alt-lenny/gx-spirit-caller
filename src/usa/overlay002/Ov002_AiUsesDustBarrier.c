#include "../game/ov002_ai.h"

extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int cardId));
extern int Card_IsNormalMonster(int id);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesDustBarrier(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsNormalMonster) == 0) {
        return 0;
    }
    if (Ov002_AiCompareBoards(effect->player) <= 0) {
        return 0;
    }
    return Ov002_AiAcceptsFieldDuplicate(effect, previous);
}
