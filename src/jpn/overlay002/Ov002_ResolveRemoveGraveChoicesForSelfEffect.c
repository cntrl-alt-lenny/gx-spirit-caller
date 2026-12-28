#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

/* Removes up to two chosen cards of the Graveyard from play and adds an effect of 300 per card to
 * this monster. */
int Ov002_ResolveRemoveGraveChoicesForSelfEffect(Ov002Effect *effect) {
    Ov002CardWord *card;
    int slot, copy, filter;
    u32 i;

    slot = effect->slot;
    copy = effect->copy;
    card = &DUEL.players[effect->player & 1].slots[slot].card;
    if (copy != card->index * 2 + card->player) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].slots[slot].faceUp == 0) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
            return 0;
        }
        filter = Ov002_GetCardListArgument(effect);
        if (Ov002_ListCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_REMOVE_FROM_GRAVE);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(effect->player, LIST_ADJUSTED_BASE + 2, effect->id, 0);
        return 0x7e;
    case 0x7e:
        for (i = 0; i < DUEL.dialogResult; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(effect->player, Ov002_GetListCardByOrder(i + 1),
                    0);
        }
        Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 0x12,
                (u16)(DUEL.dialogResult * 300));
        return 0;
    }
    return 0;
}
