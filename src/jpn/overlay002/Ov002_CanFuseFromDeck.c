#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_field.h"
#include "../game/ov002_fusion_effect.h"

#define FRAME_FUSION 3

extern int Card_GetFrame(int id);
extern int Card_AllowsFusionSummon(int id);               /* 0 for the few ids it lists */
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_GetDeckFusionMaterialAction(int player, int area, int index);

/* Whether the deck alone holds the materials of the Fusion Monster, with no substitute. Records
 * the copies it would use in FUSION.copies. */
int Ov002_CanFuseFromDeck(int player, int fusionId) {
    u32 i;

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
    FUSION.unk6b0 = 1;          /* rules out substitutes */
    Ov002_LoadFusionRequirements();
    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        if (Ov002_GetDeckFusionMaterialAction(player, DECK, i)) {
            Ov002_MatchFusionMaterialCard(DUEL.players[player & 1].deck[i].id, 1);
            FUSION.copies[(FUSION.start + FUSION.index++) & 127] =
                    COPY(DUEL.players[player & 1].deck[i]);
            if (FUSION.index >= FUSION.required) {
                return 1;
            }
        }
    }
    return 0;
}
