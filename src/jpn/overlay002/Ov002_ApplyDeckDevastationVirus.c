#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_FindInHand(int player, unsigned int copy);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);

int Ov002_ApplyDeckDevastationVirus(void) {
    int changed, pass, side;
    int nodeIndex;
    Ov002Node *node;
    int handIndex;

    changed = 0;
    for (pass = 0; pass < 2; pass++) {
        side = DUEL.turnPlayer ^ pass;
        if (!Ov002_SlotHasEffectKind(side, PLAYER_EFFECTS, DECK_DEVASTATION_VIRUS, 2)) {
            continue;
        }
        nodeIndex = SLOT(side, PLAYER_EFFECTS).chain;
        while (nodeIndex) {
            node = &DUEL.nodes[nodeIndex];
            nodeIndex = node->next;
            if (node->kind != 2 || node->effectId != DECK_DEVASTATION_VIRUS) {
                continue;
            }
            handIndex = Ov002_FindInHand(side, node->value);
            if (handIndex >= 0) {
                if (!changed) {
                    Ov002_QueueShowCardEffect(1 - side, DECK_DEVASTATION_VIRUS);
                }
                Ov002_DestroyHandCard(side, handIndex, &DUEL.players[side & 1].hand[handIndex], 1);
                changed = 1;
            }
            Ov002_QueueUpdateEffectNodeToClear(
                    side, PLAYER_EFFECTS, DECK_DEVASTATION_VIRUS, node->value);
        }
    }
    return changed;
}
