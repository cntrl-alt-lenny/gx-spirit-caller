#include "../game/ov002_effect_steps.h"

extern unsigned int Ov002_FindCard(unsigned int copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* Removes the targets that are still in a grave from play. If one of them may not be removed, none
 * is. A location has the player in bits 0-7, the area in bits 8-15 and the index above. */
int Ov002_ResolveRemoveGraveTargets(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int count, i;

    count = effect->unk7;
    if (count != 0) {
        for (i = count - 1; i >= 0; i--) {
            int location, area, player;

            location = Ov002_FindCard(Ov002_GetTargetCopy(effect, i));
            area = ((int)(u16)location >> 8) & 0xff;
            if (area == GRAVE) {
                player = location & 0xff;
                if (Ov002_CanRemoveFromGrave(effect->player, player) == 0) {
                    return 0;
                }
            }
        }
        Ov002_BeginEventGroup();
        count = effect->unk7;
        for (i = count - 1; i >= 0; i--) {
            int location, area, player;

            location = Ov002_FindCard(Ov002_GetTargetCopy(effect, i));
            area = ((int)(u16)location >> 8) & 0xff;
            if (area == GRAVE) {
                u16 index = (u16)((u32)location >> 16);
                Ov002CardWord *card;
                int owner;

                player = location & 0xff;
                card = Ov002_GetCardWord(player, area, index);
                owner = card->player;
                Ov002_QueueRemoveFromPlayByGraveCopy(owner, card, effect->player != owner);
            }
        }
        Ov002_EndEventGroup();
    }
    return 0;
}
