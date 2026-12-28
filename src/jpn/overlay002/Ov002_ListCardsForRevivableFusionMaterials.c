#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* POLYMERIZATION marks material links on the Fusion Monster. Check each
 * copy is still marked in this Graveyard and can be summoned. */
void Ov002_ListCardsForRevivableFusionMaterials(int player, int unusedEffectId, int copy) {
    int graveIndex;
    Ov002Node *nodes;
    u32 next;
    Ov002Player *owner;

    next = DUEL.records[copy].chain;
    if (next == 0) {
        return;
    }
    owner = &DUEL.players[player & 1];
    nodes = gOv002_Duel_EffectNodes;
    do {
        Ov002Node *node = &nodes[next];

        next = node->next;
        if (node->kind < FIRST_LINK_KIND && node->effectId == POLYMERIZATION) {
            graveIndex = Ov002_FindInGrave(player, node->value);
            if (graveIndex >= 0) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
                    if (owner->grave[graveIndex].moveMarks != 0) {
                        Ov002_AddToCardList(player, GRAVE, graveIndex);
                    }
                }
            }
        }
    } while (next != 0);
}
