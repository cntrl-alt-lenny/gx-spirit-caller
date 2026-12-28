#include "../game/ov002_event_detail.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

#define EVENTS_OFFSET 0x5dc             /* of Ov002Chain.events */

extern int Ov002_FitsSlotTargetableOwnMonster(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhereExcept(void *effect, Ov002SlotTest test, int exceptLocation);

/* The first target (none stored yet) is a face-down Defense Position monster that the opponent
 * just Special Summoned or Set, with an own target left besides it. The second is an own
 * monster. */
int Ov002_FitsSlotDDTrapHole(Ov002Effect *effect, int player, int slot) {
    unsigned int i;
    u8 *cursor;
    Ov002EventDetail *event;
    unsigned int count;
    if (effect->choiceCount == 0) {
        if (SLOT(player, slot).card.id == 0) {
            return 0;
        }
        if (slot >= MONSTER_SLOTS) {
            return 0;
        }
        if (SLOT(player, slot).faceUp != 0) {
            return 0;
        }
        if (SLOT(player, slot).battlePosition == 0) {
            return 0;
        }
        if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
            return 0;
        }
        cursor = (u8 *)&EFFECTS;
        i = 0;
        count = EFFECTS.eventCount;
        if (i < count) {
            event = gOv002_Chain_EventDetails;
            do {
                /* cursor moves a byte at a time, so this reads events[i]: a Special Summon or a
                 * Set. The original adds the complement instead of subtracting. */
                if ((u8)(cursor[EVENTS_OFFSET] + (0x100 - EVENT_SPECIAL_SUMMON)) <= 1) {
                    if (player == event->summon.player && slot == event->summon.slot) {
                        if (1 - effect->player == (player ^ event->summon.opposingSide) &&
                                event->summon.faceUp == 0 && event->summon.position != 0) {
                            u16 location = (u8)player | ((u8)slot << 8);
                            return Ov002_CountSlotsWhereExcept(effect,
                                    Ov002_FitsSlotTargetableOwnMonster, location) > 0;
                        }
                    }
                }
                i++;
                cursor++;
                event++;
            } while (i < count);
        }
    } else {
        return Ov002_FitsSlotTargetableOwnMonster(effect, player, slot);
    }
    return 0;
}
