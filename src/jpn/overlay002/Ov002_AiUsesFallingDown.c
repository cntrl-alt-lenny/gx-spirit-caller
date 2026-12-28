#include "../game/ov002_ai.h"

extern int Card_IsArchfiend(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int cardId));
extern int Ov002_AiUsesControlEquip(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_AiUsesFallingDown(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsArchfiend) == 0) {
        return 0;
    }
    return Ov002_AiUsesControlEquip(effect, previous);
}
