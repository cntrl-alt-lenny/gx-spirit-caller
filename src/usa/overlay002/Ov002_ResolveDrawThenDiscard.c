#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

int Ov002_ResolveDrawThenDiscard(Ov002Effect *effect) {
    int side;
    int drawCount = 0;

    switch (effect->id) {
    case GRACEFUL_CHARITY:
        drawCount = 3;
        side = effect->targets[0] & 1;
        break;
    case SPIRAL_SPEAR_STRIKE:
        drawCount = 2;
        side = effect->player;
        break;
    case TREASURE_MAP:
        drawCount = 2;
        side = effect->player;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = DUEL.players[side & 1].handCount;
        Ov002_DrawCards(side, drawCount);
        return 0x7f;
    case 0x7f: {
        u32 count = DUEL.players[side & 1].handCount;
        u32 i;
        int hits = 0;
        i = 0;
        int delta = count - EFFECTS.targetIndex;
        if (i < count) {
            Ov002CardWord *node;
            Ov002Player *player = &DUEL.players[side & 1];
            node = player->hand;
            do {
                if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, PARASITE_PARACIDE, node->index *
                        2 +
                        node->player) != 0) {
                    hits++;
                }
                i++;
                node++;
            } while (i < player->handCount);
        }
        int amount = delta - 1;
        if (hits > 1) {
            amount -= hits - 1;
        }
        if (amount > 0) {
            Ov002_RequestDiscard(side, amount, 0, 0);
        }
        return 0x7e;
    }
    }
    return 0;
}
