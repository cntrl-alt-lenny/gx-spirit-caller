#include "../game/ov002_effect_steps.h"

/* These open and close a group of events. */
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern u32 Ov002_FindCard(u32 copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

/* Removes from play the targets still in a Graveyard. The monster then gains 300 ATK for each,
 * if it is still face-up in its slot. */
int Ov002_ResolveWhiteHornsD(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!Ov002_CanRemoveFromGrave(effect->player, 1 - effect->player)) {
            return 0;
        }
        EFFECTS.targetIndex = 0;        /* counts the cards removed */
        if (effect->choiceCount) {
            int i;

            Ov002_BeginEventGroup();
            for (i = effect->choiceCount - 1; i >= 0; i--) {
                u32 location = Ov002_FindCard(Ov002_GetTargetCopy(effect, i));
                int area = (u8)((u16)location >> 8);

                if (area == GRAVE) {
                    Ov002CardWord *card = Ov002_GetCardWord((u8)location, area,
                            (u16)(location >> 16));
                    Ov002_QueueRemoveFromPlayByGraveCopy(card->player, card,
                            effect->player != card->player);
                    EFFECTS.targetIndex++;
                }
            }
            Ov002_EndEventGroup();
        }
        return 0x7f;
    case 0x7f: {
        int player = effect->player;
        int slot = effect->slot;
        Ov002CardWord *card = &SLOT(player, slot).card;

        if (effect->copy != COPY(*card)) {
            return 0;
        }
        if (SLOT(player, slot).faceUp == 0) {
            return 0;
        }
        Ov002_QueueAddSlotEffect(player, slot, effect->id, 3, (u16)(EFFECTS.targetIndex * 300));
        return 0;
    }
    }
    return 0;
}
