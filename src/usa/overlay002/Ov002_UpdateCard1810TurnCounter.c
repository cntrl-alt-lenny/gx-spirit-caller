#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"

extern char gOv002_Duel_SlotCounter[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);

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
                count = (unsigned short)*(
                        unsigned int *)(gOv002_Duel_SlotCounter + rowOffset + slot * sizeof(Ov002Slot));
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
