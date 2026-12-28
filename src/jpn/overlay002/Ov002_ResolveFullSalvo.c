#include "../game/ov002_effect_steps.h"

#define GRAVE_COUNT EFFECTS.targetIndex

extern void Ov002_SendHandCardToGrave(int a, void *b, int c);
extern int Ov002_GoesToGrave(int copy);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);

/* Count only the hand cards that go to the Graveyard. */
int Ov002_ResolveFullSalvo(Ov002Effect *effect) {
    unsigned int player;
    Ov002CardWord *hand;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        GRAVE_COUNT = 0;
        /* fall through */
    case 0x7f:
        player = effect->player;
        if (DUEL.players[player & 1].handCount != 0) {
            Ov002_SendHandCardToGrave(player, DUEL.players[player & 1].hand, 0);
            hand = DUEL.players[effect->player & 1].hand;
            if (Ov002_GoesToGrave(COPY_AT(hand)) != 0) {
                GRAVE_COUNT++;
            }
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_DealEffectDamage(effect, 1 - effect->player, GRAVE_COUNT * 200);
        return 0;
    }
    return 0;
}
