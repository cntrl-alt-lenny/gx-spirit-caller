#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonsters(int player);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern void Ov002_ShowOpponentSelection(int player, int selection);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);

/* The opponent chooses: discard one random card, or pick one of their monsters to be destroyed. */
int Ov002_ResolveDarkCoffin(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[(1 - effect->player) & 1].handCount != 0 ||
                Ov002_CountMonsters(1 - effect->player) != 0) {
            Ov002_RequestCardPrompt(1 - effect->player, effect->id);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_ShowOpponentSelection(effect->player,
                Ov002_GetEffectOptionMessage(effect->id, DUEL.replyValues[0]));
        return 0x7e;
    case 0x7e:
        switch (DUEL.replyValues[0]) {
        case 0:
            Ov002_RequestRandomDiscard(1 - effect->player, 1, 1);
            return 0;
        case 1:
            Ov002_RequestChooseEffectTarget(1 - effect->player, effect->id, 0);
            break;
        }
        return 0x7d;
    case 0x7d: {
        int target = DUEL.replyValues[0]; /* player in the low byte, slot in the high byte */

        Ov002_DestroySlot(effect, target & 0xff, (target >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}
