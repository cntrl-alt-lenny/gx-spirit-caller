#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsElementalHero(int id);

/* Without a chosen Fusion Monster (0): the Elemental Hero ones that can be made now.
 * With one: its possible materials on the field and in the grave. */
void Ov002_ListCardsForHeroFusionAndMaterials(int player, int unusedCard, int fusionId) {
    if (fusionId == 0) {
        u32 i;

        for (i = 0; i < DUEL.players[player & 1].extraCount; i++) {
            int id = DUEL.players[player & 1].extra[i].id;

            if (Card_IsElementalHero(id) != 0 &&
                    Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0 &&
                    Ov002_CanFuseFromFieldOrGrave(player, id) != 0) {
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            }
        }
    } else {
        int slot;

        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_GetFieldOrGraveFusionAction(player, slot, 0) != 0) {
                Ov002_AddToCardList(player, slot, 0);
            }
        }
        if (Ov002_CanRemoveFromGrave(player, player) != 0) {
            u32 i;

            for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
                if (Ov002_GetFieldOrGraveFusionAction(player, GRAVE, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
            }
        }
    }
}
