#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueRemoveFromPlayByDeckCopy(int player, int copy, int flags);
extern void Ov002_QueueDeckShuffle(int player);

/* Removes a chosen deck card from play and keeps its copy number with this card. With nothing to
 * choose this card goes to the grave. */
int Ov002_ResolveDifferentDimensionCapsule(Ov002Effect *effect) {
    Ov002CardWord *chosen;
    u32 copy;
    Ov002CardWord *own;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            effect->copyFlags |= 8; /* sendToGrave */
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_LIST_TARGET);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7e;
    case 0x7e:
        chosen = Ov002_GetChosenListCard();
        copy = Ov002_GetChosenListCard()->index * 2 + chosen->player;
        Ov002_QueueRemoveFromPlayByDeckCopy(effect->player, copy, 0x80);
        own = &SLOT(effect->player, effect->slot).card;
        if (COPY_AT(own) == effect->copy) {
            Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, (u16)copy);
        }
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
