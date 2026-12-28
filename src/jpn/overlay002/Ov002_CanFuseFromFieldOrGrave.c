#include "../game/ov002_field.h"
#include "../game/ov002_fusion_effect.h"

#define FRAME_FUSION 3

extern int Card_GetFrame(int id);
extern int Card_AllowsFusionSummon(int fusionId);
extern int Card_AllowsFusionSubstitute(int fusionId);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_GetFieldOrGraveFusionAction(int player, int area, int index);

/* Save accepted copies in FUSION.copies, field first, then removable Graveyard cards. */
int Ov002_CanFuseFromFieldOrGrave(int player, int fusionId) {
    int index;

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
    FUSION.unk6b0 = Card_AllowsFusionSubstitute(fusionId) == 0;     /* 1 rules out substitutes */
    Ov002_LoadFusionRequirements();
    for (index = 0; index <= LAST_MONSTER_SLOT; index++) {
        if (Ov002_GetFieldOrGraveFusionAction(player, index, 0)) {
            Ov002_MatchFusionMaterialSlot(player, index, 1);
            FUSION.copies[(FUSION.start + FUSION.index++) & 127] = COPY(SLOT(player, index).card);
            if (FUSION.index >= FUSION.required) {
                return 1;
            }
        }
    }
    if (Ov002_CanRemoveFromGrave(player, player)) {
        for (index = 0; index < DUEL.players[player & 1].graveCount; index++) {
            if (Ov002_GetFieldOrGraveFusionAction(player, GRAVE, index)) {
                Ov002_MatchFusionMaterialCard(DUEL.players[player & 1].grave[index].id, 1);
                FUSION.copies[(FUSION.start + FUSION.index++) & 127] =
                        COPY(DUEL.players[player & 1].grave[index]);
                if (FUSION.index >= FUSION.required) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
