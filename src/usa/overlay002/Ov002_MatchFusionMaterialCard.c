#include "../game/ov002_fusion_effect.h"

enum { TYPE_MACHINE = 7, LAST_MONSTER_TYPE = 0x14 };

extern int gOv002_FusionMaterials[]; /* FUSION.materialCodes */
extern int Ov002_CardMatchesFusionRequirement(int requirement, int cardId);
extern int Card_IsFusionSubstitute(int card);

/* With use set, consume a unique match or count an ambiguous one.
 * A substitute can match several named requirements during the scan.
 * Committing one blocks further substitutes. Type requirements never accept them. */
int Ov002_MatchFusionMaterialCard(int cardId, int use) {
    int i;
    int last = -1;
    int matches = 0;
    int substitutes = 0;
    int fusionId = FUSION.fusionId;
    int required = FUSION.required;
    int requirement;

    if (fusionId == CHIMERATECH_OVERDRAGON && use == 2) {
        required = 2;
        FUSION.materialCodes[1] = TYPE_MACHINE;
    }

    for (i = 0; i < required; i++) {
        requirement = FUSION.materialCodes[i];
        if (Ov002_CardMatchesFusionRequirement(requirement, cardId)) {
            last = i;
            matches++;
        } else if (requirement > LAST_MONSTER_TYPE && FUSION.blockSubstitutes == 0) {
            if (Card_IsFusionSubstitute(cardId)) {
                last = i;
                matches++;
                substitutes++;
            }
        }
    }
    if (matches != 0) {
        if (use != 0) {
            if (matches > 1) {
                FUSION.ambiguousMatches++;
                if (matches == substitutes) {
                    FUSION.blockSubstitutes = 1;
                }
            } else {
                gOv002_FusionMaterials[last] = 0;
                if (substitutes != 0) {
                    FUSION.blockSubstitutes = 1;
                }
            }
        }
        return 1;
    }
    return 0;
}
