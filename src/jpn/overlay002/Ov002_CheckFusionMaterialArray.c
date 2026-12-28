#include "../game/ov002_fusion_effect.h"
extern int Card_AllowsFusionSummon(int);
extern int Card_AllowsFusionSubstitute(int a0);
extern void Ov002_LoadFusionRequirements(void);
extern int Ov002_MatchFusionMaterialCard(int cardId, int use);

extern int Card_AllowsFusionSummon(int fusionId);
extern int Card_AllowsFusionSubstitute(int fusionId);

/* Can the Fusion Monster be made of these cards, all of them used? */
int Ov002_CheckFusionMaterialArray(int fusionId, int materialCount, Ov002CardWord *cards) {
    int i;

    if (Card_AllowsFusionSummon(fusionId) == 0) {
        return 0;
    }
    FUSION.fusionId = fusionId;
    FUSION.required = materialCount;
    FUSION.unk6b0 = Card_AllowsFusionSubstitute(fusionId) == 0;
    FUSION.ambiguousMatches = 0;
    Ov002_LoadFusionRequirements();
    for (i = 0; i < (int)FUSION.required; i++) {
        if (Ov002_MatchFusionMaterialCard(DUEL.records[COPY(cards[i])].id, 2) == 0) {
            return 0;
        }
    }
    /* No card met the first requirement. One that meets both requirements counts as ambiguous. */
    if (FUSION.fusionId == CHIMERATECH_OVERDRAGON && FUSION.materialCodes[0] != 0 &&
            FUSION.ambiguousMatches == 0) {
        return 0;
    }
    return 1;
}
