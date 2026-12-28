#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern void Ov002_BeginEventGroup(void);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int player, int amount);
extern void *Ov002_GetCardWordByCopy(int copy);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_EndEventGroup(void);

/* Both players choose a hand card: targets[0] and targets[1] keep the copies. Both cards are
 * shown. The player with the lower Level is dealt 1000 damage and sends that card to the grave; at
 * the same Level neither happens. */
int Ov002_ResolveAnte(Ov002Effect *effect, Ov002Effect *context) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateEffect(effect, context) == 0) {
            return 0;
        }
        Ov002_RequestChooseHandCard(effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        effect->targets[0] = DUEL.replyValues[1];
        Ov002_RequestChooseHandCard(1 - effect->player, effect->id);
        return 0x7e;
    case 0x7e: {
        int ownLevel, otherLevel;

        effect->targets[1] = DUEL.replyValues[1];
        Ov002_QueueShowHandCard(effect->player, effect->targets[0]);
        Ov002_QueueShowHandCard(1 - effect->player, effect->targets[1]);
        ownLevel = Ov002_GetHandCardLevel(effect->player, effect->targets[0]);
        otherLevel = Ov002_GetHandCardLevel(1 - effect->player, effect->targets[1]);
        Ov002_BeginEventGroup();
        if (ownLevel > otherLevel) {
            void *card;

            Ov002_DealEffectDamage(effect, 1 - effect->player, 1000);
            card = Ov002_GetCardWordByCopy(effect->targets[1]);
            Ov002_SendHandCardToGrave(1 - effect->player, card, 0);
        } else if (ownLevel < otherLevel) {
            void *card;

            Ov002_DealEffectDamage(effect, effect->player, 1000);
            card = Ov002_GetCardWordByCopy(effect->targets[0]);
            Ov002_SendHandCardToGrave(effect->player, card, 0);
        }
        Ov002_EndEventGroup();
        break;
    }
    }
    return 0;
}
