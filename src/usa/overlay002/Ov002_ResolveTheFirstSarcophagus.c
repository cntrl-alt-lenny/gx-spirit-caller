#include "game/card_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_summon.h"

/* In event 5 the slot counter selects The Second Sarcophagus, then The Third Sarcophagus.
 * Each goes from hand or deck to a Spell and Trap zone. Otherwise targets[2] requests a summon
 * from a list choice. */
int Ov002_ResolveTheFirstSarcophagus(Ov002Effect *effect, Ov002Effect *previous) {
    int player, slot, counter, cardId, zone, copy;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->event == 5) {
        player = effect->player;
        slot = effect->slot;
        counter = DUEL.players[player & 1].slots[slot].counter;
        cardId = 1;
        zone = Ov002_FindFreeSpellZone(player);
        if (effect->copy !=
            DUEL.players[effect->player & 1].slots[effect->slot].card.index * 2 +
                    DUEL.players[effect->player & 1].slots[effect->slot].card.player) {
            return 0;
        }
        switch (counter) {
        case 0:
            cardId = THE_SECOND_SARCOPHAGUS;
            break;
        case 1:
            cardId = THE_THIRD_SARCOPHAGUS;
            break;
        }
        switch (EFFECTS.resolveResult) {
        case RESOLVE_BEGIN:
            if (Ov002_ListCards(effect->player, effect->id, cardId) == 0) {
                Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
                return 0;
            } else {
                Ov002_ShowPrompt(player, 246);
                EFFECTS.targetIndex = 1; /* shuffle even if the card comes from the hand */
                return 0x7f;
            }
        case 0x7f:
            Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, cardId);
            return 0x7e;
        case 0x7e:
            switch (Ov002_GetChosenListArea()) {
            case HAND:
                card = Ov002_GetChosenListCard();
                copy = Ov002_GetChosenListCard()->index * 2 + card->player;
                Ov002_QueueMoveCopyToSlot(player, HAND, copy, player, zone, 1, 0);
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, GRAVEROBBER, copy) != 0) {
                    Ov002_QueueShowCardEffect(player, GRAVEROBBER);
                    Ov002_DealEffectDamage(effect, player, 2000);
                }
                if (EFFECTS.targetIndex != 0) {
                    Ov002_QueueDeckShuffle(player);
                }
                break;
            case DECK:
                Ov002_PlaceDeckCardByName(player, (u16)cardId, zone);
                Ov002_QueueDeckShuffle(player);
                break;
            }
            return 0x78;
        case 0x78:
            if (counter < 2) {
                Ov002_QueueSetSlotCounter(player, slot, counter + 1);
            }
            if (Ov002_FindFaceUpSpellOrTrap(player, THE_SECOND_SARCOPHAGUS) >= 0 &&
                Ov002_FindFaceUpSpellOrTrap(player, THE_THIRD_SARCOPHAGUS) >= 0) {
                Ov002_TryTriggerEffect(SLOT_TRIGGER(player, slot, effect->id),
                                       (u16)(DUEL.players[player & 1].slots[slot].card.index * 2 +
                                             DUEL.players[player & 1].slots[slot].card.player),
                                       0);
            }
            return 0;
        case 0x6e:
            Ov002_QueueSetHandOpen(player, 1);
            return 0x6d;
        case 0x6d:
            Ov002_RequestShowOtherDeck(1 - player);
            return 0x6c;
        case 0x6c:
            Ov002_QueueSetHandOpen(player, 0);
            return 0x64;
        case 0x64:
            Ov002_QueueDeckShuffle(player);
            return 0;
        }
    } else if (effect->targets[2] != 0) {
        return Ov002_ResolveSummonNamedListChoice(effect, previous);
    }
    return 0;
}
