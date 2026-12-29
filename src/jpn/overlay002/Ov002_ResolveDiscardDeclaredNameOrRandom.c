#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_moves.h"

extern int Card_HasSameName(int first, int second);

/* The other player's hand is opened, and its cards with the name in targets[0] are discarded. If
 * there are none, Mind Crush makes the effect's own player discard at random. */
int Ov002_ResolveDiscardDeclaredNameOrRandom(Ov002Effect *effect, Ov002Effect *previous) {
    u32 i;
    int id = effect->targets[0];

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        Ov002_QueueSetHandOpen(1 - effect->player, 1);
        if (Ov002_CountInHand(1 - effect->player, (u16)id) == 0) {
            return 0x78;
        }
        Ov002_ShowPrompt(effect->player, MSG_VIEW_HAND);
        return 0x7f;
    case 0x7f:
        Ov002_BeginEventGroup();
        i = 0;
        if (i < DUEL.players[(1 - effect->player) & 1].handCount) {
            do {
                if (Card_HasSameName(DUEL.players[(1 - effect->player) & 1].hand[i].id, id) != 0) {
                    Ov002_DiscardHandCard((1 - effect->player), i, 1);
                }
                i++;
            } while (i < DUEL.players[(1 - effect->player) & 1].handCount);
        }
        Ov002_EndEventGroup();
        return 0x64;
    case 0x78:
        Ov002_ShowPrompt(effect->player, MSG_NO_HAND_TARGET);
        return 0x77;
    case 0x77:
        if (effect->id == MIND_CRUSH) {
            Ov002_RequestRandomDiscard(effect->player, 0, 1);
        }
        return 0x64;
    case 0x64:
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
