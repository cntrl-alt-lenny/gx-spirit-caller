#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

/* No card can answer this event, see Ov002_CanReplyToChainLink. */
enum { EVENT_FORCED_ACTIVATION = 34 };

extern unsigned int Card_GetType(int id);
extern void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);
extern int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_QueueEffectWithoutValue(int trigger, int copy);
extern int Ov002_CanPlaySetSlotById(int side, int slot, int id);

/* Turns the face-down target up. A Trap is activated or, if it cannot be, its destruction is tried
 * in the next step. Any other card, or any card while unk4 is set, is turned down again. At the
 * end, if there is a card in the slot of this effect, it is asked back to the Deck and the Deck of
 * that card's owner is shuffled. */
int Ov002_ResolveBaitDoll(Ov002Effect *effect) {
    int player, slot;
    int id;
    int owner;
    int target;
    Ov002Slot *entry;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            target = Ov002_GetTargetSlot(effect, 0);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            id = SLOT(player, slot).card.id;
            if (id != 0 && SLOT(player, slot).faceUp == 0) {
                Ov002_FlipCardByEffect(effect, player, slot, 0);
                Ov002_QueueSendCardId(player, id);
                Ov002_QueueWait(30);
                if (Card_GetType(id) == CARD_TYPE_TRAP && effect->unk4 == 0) {
                    if (Ov002_CanPlaySetSlotById(player, slot, id)) {
                        Ov002_QueueCardActivation(player, slot, COPY(SLOT(player, slot).card));
                        Ov002_QueueEffectWithoutValue(
                                CARD_TRIGGER(EVENT_FORCED_ACTIVATION << 25, player, slot, id),
                                (u16)COPY(SLOT(player, slot).card));
                    } else {
                        return 0x7f;
                    }
                } else {
                    Ov002_FlipCardByEffect(effect, player, slot, 0);
                }
            }
        }
        return 0x64;
    case 0x7f:
        target = Ov002_GetTargetSlot(effect, 0);
        Ov002_TryDestroySlot(effect, (u8)target, (u8)((u16)target >> 8));
        return 0x64;
    case 0x64:
        entry = &SLOT(effect->player, effect->slot);
        if (entry->card.id != 0) {
            owner = entry->card.player;
            Ov002_ReturnSlotToDeck(effect, effect->player, effect->slot);
            Ov002_QueueDeckShuffle(owner);
        }
        return 0;
    default:
        return 0;
    }
}
