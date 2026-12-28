#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* Goes through the Polymerization entries in the record of a copy. Each names another copy, which
 * is listed if it is in the player's graveyard, can be summoned and has unk15 set. */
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
                    if (owner->grave[graveIndex].unk15 != 0) {
                        Ov002_AddToCardList(player, GRAVE, graveIndex);
                    }
                }
            }
        }
    } while (next != 0);
}
