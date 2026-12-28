#include "../game/ov002_field.h"
#include "../game/ov002_fusion_effect.h"

#define FRAME_FUSION 3

extern int Card_GetFrame(int id);
extern int Card_AllowsFusionSummon(int id);
extern int Card_AllowsFusionSubstitute(int id);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_GetFieldOrGraveFusionAction(int player, int area, int index);

/* Whether the player's monsters on the field and in the Graveyard are enough materials for the
 * Fusion Monster. Records the copies it would use in FUSION.copies. */
int Ov002_CanFuseFromFieldOrGrave(int player, int fusionId) {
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
    FUSION.unk6b0 = Card_AllowsFusionSubstitute(fusionId) == 0;     /* 1 rules out substitutes */
    Ov002_LoadFusionRequirements();
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (Ov002_GetFieldOrGraveFusionAction(player, i, 0)) {
            Ov002_MatchFusionMaterialSlot(player, i, 1);
            FUSION.copies[(FUSION.start + FUSION.index++) & 127] = COPY(SLOT(player, i).card);
            if (FUSION.index >= FUSION.required) {
                return 1;
            }
        }
    }
    if (Ov002_CanRemoveFromGrave(player, player)) {
        for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
            if (Ov002_GetFieldOrGraveFusionAction(player, GRAVE, i)) {
                Ov002_MatchFusionMaterialCard(DUEL.players[player & 1].grave[i].id, 1);
                FUSION.copies[(FUSION.start + FUSION.index++) & 127] =
                        COPY(DUEL.players[player & 1].grave[i]);
                if (FUSION.index >= FUSION.required) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
