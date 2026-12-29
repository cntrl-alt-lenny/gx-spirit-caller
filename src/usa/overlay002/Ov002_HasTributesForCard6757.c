#include "../game/ov002_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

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
