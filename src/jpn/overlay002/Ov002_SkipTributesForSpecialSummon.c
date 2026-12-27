#include "../game/ov002_summon.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_OfferBigEvolutionPill(void);
extern int Ov002_ChooseSummonTributes(void);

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
