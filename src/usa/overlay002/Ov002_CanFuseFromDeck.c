#include "../game/ov002_field.h"
#include "../game/ov002_fusion_effect.h"

#define FRAME_FUSION 3

extern int Card_GetFrame(int id);
extern int Card_AllowsFusionSummon(int fusionId);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_GetDeckFusionMaterialAction(int player, int area, int index);

/* Record Deck copies in order. Substitutes are excluded. */
int Ov002_CanFuseFromDeck(int player, int fusionId) {
    u32 deckIndex;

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
    FUSION.unk6b0 = 1;
    Ov002_LoadFusionRequirements();
    for (deckIndex = 0; deckIndex < DUEL.players[player & 1].deckCount; deckIndex++) {
        if (Ov002_GetDeckFusionMaterialAction(player, DECK, deckIndex)) {
            Ov002_MatchFusionMaterialCard(DUEL.players[player & 1].deck[deckIndex].id, 1);
            FUSION.copies[(FUSION.start + FUSION.index++) & 127] =
                    COPY(DUEL.players[player & 1].deck[deckIndex]);
            if (FUSION.index >= FUSION.required) {
                return 1;
            }
        }
    }
    return 0;
}
