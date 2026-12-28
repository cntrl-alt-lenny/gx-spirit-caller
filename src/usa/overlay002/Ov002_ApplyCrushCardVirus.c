#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_FindInHand(int player, unsigned int copy);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);

int Ov002_ApplyCrushCardVirus(void) {
    int changed = 0;
    int player;
    u32 nodeIndex;
    Ov002Node *effect;
    int handIndex;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        if (Ov002_SlotHasEffectKind(player, PLAYER_EFFECTS, CRUSH_CARD_VIRUS, 2)) {
            nodeIndex = SLOT(player, PLAYER_EFFECTS).chain;
            while (nodeIndex != 0) {
                effect = &DUEL.nodes[nodeIndex];
                nodeIndex = effect->next;
                if (effect->kind == 2 && effect->effectId == CRUSH_CARD_VIRUS) {
                    handIndex = Ov002_FindInHand(player, effect->value);
                    if (handIndex >= 0) {
                        if (changed == 0) {
                            Ov002_QueueShowCardEffect(1 - player, CRUSH_CARD_VIRUS);
                        }
                        Ov002_DestroyHandCard(player, handIndex,
                                &DUEL.players[player & 1].hand[handIndex], 1);
                        changed = 1;
                    }
                    Ov002_QueueUpdateEffectNodeToClear(
                            player, PLAYER_EFFECTS, CRUSH_CARD_VIRUS, effect->value);
                }
            }
        }
    }
    return changed;
}
