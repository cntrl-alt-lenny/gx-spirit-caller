#include "../game/ov002_player_fields.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

int Ov002_UpdateCard1810TurnCounter(void) {
    int player, slot, rowOffset;
    char *cursor;
    unsigned int flags;
    unsigned short count;

    if (TURN.phase == 7) {
        return 0;
    }
    player = TURN.turnPlayer;
    rowOffset = PLAYER_OFFSET(player);
    cursor = (char *)&DUEL + rowOffset;
    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor += sizeof(Ov002Slot)) {
        if (Ov002_GetSlotCardId(player, slot) == 0x1810 && CURSOR_SLOT(cursor).faceUp != 0) {
            flags = CURSOR_SLOT(cursor).flags;
            if (!(((flags >> 1) | (flags >> 2)) & 1) &&
                    (int)TURN.turnCount + 1 !=
                            (unsigned short)(CURSOR_SLOT(cursor).counter >> 16)) {
                /* The low half of counter is reloaded from the slot counter base. */
                count = (unsigned short)*(
                        unsigned int *)((char *)gOv002_Duel_SlotCounter + rowOffset + slot * sizeof(Ov002Slot));
                Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                Ov002_QueueSetSlotCounter(player, slot,
                        (unsigned short)(count + 1) |
                                ((unsigned short)((int)TURN.turnCount + 1) << 16));
                return 1;
            }
        }
    }
    return 0;
}
