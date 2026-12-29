#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_resolve_moves.h"

/* Removes the targets that are still in a grave from play. If one of them may not be removed, none
 * is. A location has the player in bits 0-7, the area in bits 8-15 and the index above. */
int Ov002_ResolveRemoveGraveTargets(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int count, i;

    count = effect->choiceCount;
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
        count = effect->choiceCount;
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
