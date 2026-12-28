#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "game/ov002_choice_ids.h"

extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer, int slot,
        int faceUp, int battlePosition);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_PlaceDeckCardById(int player, int cardId, int slot);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern int Ov002_FindFaceUpSpellOrTrap(int player, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_RequestShowOtherDeck(int player);
extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);

/* In event 5 the source places card 0x17ae, on a later use card 0x17ad, from the hand or deck in a
 * Spell and Trap zone; its slot counter says which is next. Otherwise, with targets[2] set, the
 * effect resolves as a summon from a list choice. */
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
        case 0: cardId = 0x17ae; break;
        case 1: cardId = 0x17ad; break;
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
                Ov002_PlaceDeckCardById(player, (u16)cardId, zone);
                Ov002_QueueDeckShuffle(player);
                break;
            }
            return 0x78;
        case 0x78:
            if (counter < 2) {
                Ov002_QueueSetSlotCounter(player, slot, counter + 1);
            }
            if (Ov002_FindFaceUpSpellOrTrap(player, 0x17ae) >= 0 &&
                    Ov002_FindFaceUpSpellOrTrap(player, 0x17ad) >= 0) {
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
