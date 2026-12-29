#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/card_data.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_summon_rules.h"

/* Ov002_IsSummonTypeAndAttributeAllowed  Do its type and attribute allow a Special Summon? */

enum { TYPE_MACHINE = 7 };

extern unsigned int Card_GetType(int id);

/* Without a chosen Fusion Monster (0): the DARK Machine ones that can be made now.
 * With one: its possible materials on the field and in the Graveyard. */
void Ov002_ListCardsForOverloadFusion(int player, int effectId, int fusionId) {
    if (fusionId == 0) {
        u32 i;

        for (i = 0; i < DUEL.players[player & 1].extraCount; i++) {
            int id = DUEL.players[player & 1].extra[i].id;

            if (Card_GetAttribute(id) == ATTR_DARK && Card_GetType(id) == TYPE_MACHINE &&
                    Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0 &&
                    Ov002_CanFuseFromFieldOrGrave(player, id) != 0) {
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            }
        }
    } else {
        Ov002_ListCardsForHeroFusionAndMaterials(player, effectId, fusionId);
    }
}
