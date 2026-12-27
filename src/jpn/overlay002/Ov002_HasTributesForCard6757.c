#include "../game/ov002_summon.h"

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_GetSpecialSummonTributeCount(int cardId);
extern int Ov002_CountSlotsPassingTest(int (*test)(int, int, int));
extern int Ov002_FilterTributeForCard6757(int player, int area, int index);

int Ov002_HasTributesForCard6757(int player, int cardId) {
    Ov002Selection *choice = &SUMMON;

    choice->player = player;
    choice->card = cardId;
    choice->specialSummon = 1;
    choice->count = 0;

    {
        int available = Ov002_CountTributableMonstersExcept(player, -1);
        int required = Ov002_GetSpecialSummonTributeCount(cardId);
        if (available < required) {
            return 0;
        }
    }
    return Ov002_CountSlotsPassingTest(Ov002_FilterTributeForCard6757) != 0;
}
