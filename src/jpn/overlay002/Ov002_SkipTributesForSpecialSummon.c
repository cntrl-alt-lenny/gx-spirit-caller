#include "../game/ov002_summon.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);

int Ov002_SkipTributesForSpecialSummon(void) {
    u32 special = SUMMON.specialSummon;
    if (special) {
        return 1;
    }
    u32 card = SUMMON.card;
    if (Card_GetType(card) == 9) {
        return Ov002_OfferBigEvolutionPill();
    }
    return Ov002_ChooseSummonTributes();
}
