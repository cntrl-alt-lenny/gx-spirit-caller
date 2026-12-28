#include "../game/ov002_fusion_effect.h"

#define FRAME_FUSION 3

extern int Card_GetFrame(int id);
extern int Card_AllowsFusionSummon(int a0);
extern int Card_AllowsFusionSubstitute(int x);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern void *Ov002_FindHandOrFieldFusionMaterial(int a);
extern s32 Ov002_FindInHand(u32 player, u32 copy);
extern u32 Ov002_FindCard(u32 copy);

/* Whether the player's hand and monsters hold all materials of the Fusion Monster. Records the
 * copies it would use in FUSION.copies. */
int Ov002_CanFuseFromHandOrField(int player, int fusionId) {
    int i;

    if (Card_GetFrame(fusionId) != FRAME_FUSION) {
        return 0;
    }
    if (Ov002_IsCardProhibited(fusionId, -1) != 0) {
        return 0;
    }
    if (Card_AllowsFusionSummon(fusionId) == 0) {
        return 0;
    }
    FUSION.fusionId = fusionId;
    FUSION.required = Ov002_GetFusionMaterialCount(fusionId);
    FUSION.index = 0;
    FUSION.unk6b0 = Card_AllowsFusionSubstitute(fusionId) == 0; /* 1 rules out substitutes */
    Ov002_LoadFusionRequirements();
    for (i = 0; i < (int)FUSION.required; i++) {
        Ov002CardWord *card = Ov002_FindHandOrFieldFusionMaterial(player);

        if (card == 0) {
            return 0;
        }
        FUSION.copies[(FUSION.start + FUSION.index++) % 128] = COPY(*card);
        if (Ov002_FindInHand(player, COPY(*card)) >= 0) {
            Ov002_MatchFusionMaterialCard(card->id, 1);
        } else {
            int location = Ov002_FindCard(COPY(*card));

            Ov002_MatchFusionMaterialSlot((u8)location, (u8)((u16)location >> 8), 1);
        }
    }
    return 1;
}
