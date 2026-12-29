#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"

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
