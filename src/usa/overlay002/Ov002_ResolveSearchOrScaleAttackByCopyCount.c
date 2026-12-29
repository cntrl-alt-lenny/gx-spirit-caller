#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_moves.h"

/* Off the field it adds the card of this id from the deck to the hand. On the field it adds a
 * listed card, returns itself to the deck and counts that on its copy. Once three returns are
 * counted it instead keeps attack times opposing monsters, in tens, on the target. */
int Ov002_ResolveSearchOrScaleAttackByCopyCount(Ov002Effect *effect) {
    int deckIndex, target, player, slot, total;

    if (effect->category == OFF_FIELD_TRIGGER) {
        switch (EFFECTS.resolveResult) {
        case RESOLVE_BEGIN:
            deckIndex = Ov002_FindInDeckById(effect->player, effect->id);
            if (deckIndex >= 0) {
                if (Ov002_AddDeckCardToHand(effect->player,
                        &DUEL.players[effect->player & 1].deck[deckIndex])) {
                    return 0x64;
                }
            }
            Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
            return 0x6f;
        case 0x6f:
            Ov002_RequestShowOtherDeck(1 - effect->player);
            return 0x64;
        case 0x64:
            Ov002_QueueDeckShuffle(effect->player);
            return 0;
        }
    } else if (Ov002_CountCopyEffects(effect->copy, effect->id) < 3) {
        switch (EFFECTS.resolveResult) {
        case RESOLVE_BEGIN:
            if (Ov002_CountListableCards(effect->player, effect->id, 0) == 0) {
                return 0;
            }
            Ov002_ShowPrompt(effect->player, MSG_LIST_TARGET);
            return 0x7f;
        case 0x7f:
            Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
            return 0x7e;
        case 0x7e:
            if (Ov002_GetChosenListArea() == GRAVE) {
                Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player,
                        Ov002_GetChosenListCard());
            } else {
                Ov002_AddDeckCardToHand(effect->player, Ov002_GetChosenListCard());
            }
            return 0x7d;
        case 0x7d: {
            int copy = effect->copy;
            int ownSlot = effect->slot;
            int controller = effect->player;
            Ov002CardWord *own = &SLOT(controller, ownSlot).card;

            if (copy != COPY_AT(own)) {
                return 0;
            }
            Ov002_ReturnSlotToDeck(effect, controller, ownSlot);
            Ov002_QueueDeckShuffle(effect->copy & 1);
            Ov002_QueueAddSlotEffectForCopy(effect->copy, effect->id, 5, 0);
            return 0;
        }
        }
    } else if (Ov002_IsTargetStillThere(effect, 0, &target)) {
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            total = Ov002_GetSlotAttack(player, slot);
            total = total * Ov002_CountMonsters(1 - effect->player) / 10;
            if (total > 65535) {
                total = 65535;
            }
            Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 2, (u16)total);
        }
    }
    return 0;
}
