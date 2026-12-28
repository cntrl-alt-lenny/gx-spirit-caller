#include "../game/ov002_fusion_effect.h"

enum { TYPE_MACHINE = 7, LAST_MONSTER_TYPE = 20 };

extern int gOv002_FusionMaterials[];

extern int Ov002_SlotMatchesFusionRequirement(int requirement, int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsFusionSubstitute(int card);

/* A slot with flag 6 set cannot supply a substitute. Chimeratech Overdragon
 * tests just two requirements when use is 2. */
int Ov002_MatchFusionMaterialSlot(int player, int slot, int use) {
    int i;
    int last = -1;
    int count = 0;
    int substitutes = 0;
    int fusionCardId = FUSION.fusionId;
    int materialCount = FUSION.required;
    int code;
    Ov002Slot *card;

    if (fusionCardId == CHIMERATECH_OVERDRAGON && use == 2) {
        materialCount = 2;
        FUSION.materialCodes[1] = TYPE_MACHINE;
    }
    for (i = 0; i < materialCount; i++) {
        code = FUSION.materialCodes[i];
        if (Ov002_SlotMatchesFusionRequirement(code, player, slot)) {
            last = i;
            count++;
        } else if (code > LAST_MONSTER_TYPE && FUSION.blockSubstitutes == 0) {
            if (Card_IsFusionSubstitute(Ov002_GetSlotCardId(player, slot))) {
                card = &gOv002_Duel.players[player & 1].slots[slot];
                if (((card->flags >> 6) & 1) == 0) {
                    last = i;
                    count++;
                    substitutes++;
                }
            }
        }
    }
    if (count != 0) {
        if (use != 0) {
            if (count > 1) {
                FUSION.ambiguousMatches++;
                if (count == substitutes) {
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
