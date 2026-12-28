#include "../game/ov002_effect_steps.h"

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

/* Each player with cards in hand discards one, this card's player first. */
int Ov002_ResolveRigrasLeever(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        int player = effect->player;
        if (DUEL.players[player & 1].handCount != 0) {
            Ov002_RequestDiscard(player, 1, 0, 0);
        }
        return 0x7e;
    }
    case 0x7e: {
        int player = 1 - effect->player;
        if (DUEL.players[player & 1].handCount != 0) {
            Ov002_RequestDiscard(player, 1, 0, 1);
        }
        return 0x7d;
    }
    case 0x7d:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
