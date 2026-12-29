#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* Summons the first target, then removes the second from play. Each must still be in a graveyard,
 * but the second step does not depend on the first. */
int Ov002_ResolveBookOfLife(Ov002Effect *effect, Ov002Effect *context) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context)) {
            u32 location = Ov002_FindCard(Ov002_GetTargetCopy(effect, 0));
            int player = (u8)location;
            int area = (u8)((u16)location >> 8);
            int index = (u16)(location >> 16);

            if (area == GRAVE && Ov002_CanSpecialSummonFromGrave(effect->player, player, index)) {
                Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[player & 1].grave[index], 1, 0);
            }
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_CanRemoveFromGrave(effect->player, 1 - effect->player)) {
            u32 location = Ov002_FindCard(Ov002_GetTargetCopy(effect, 1));
            int area = (u8)((u16)location >> 8);

            if (area == GRAVE) {
                int player = (u8)location;
                int index = (u16)(location >> 16);
                Ov002CardWord *card = &DUEL.players[player & 1].grave[index];

                Ov002_QueueRemoveFromPlayByGraveCopy(card->player, card,
                        effect->player != card->player);
            }
        }
        return 0x7e;
    }
    return 0;
}
