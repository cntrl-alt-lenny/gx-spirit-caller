#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"

extern int Card_IsNormalMonster(int id);

int Ov002_AiUsesDustBarrier(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsNormalMonster) == 0) {
        return 0;
    }
    if (Ov002_AiCompareBoards(effect->player) <= 0) {
        return 0;
    }
    return Ov002_AiAcceptsFieldDuplicate(effect, previous);
}
