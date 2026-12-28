#include "game/ov002_command_ids.h"
#include "../game/ov002_field.h"

/* An Ov002MoveLocation as a number: the player, the area, then a copy or an index. */
#define MOVE_LOCATION(player, area, index) (((index) << 6) | (((player) & 1) | ((area) << 1)))

extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_RecordEvent(int event, u32 details);

/* The card goes to the deck of its owner: on top with onTop, else to the bottom. */
void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop) {
    Ov002CardWord *card = Ov002_GetCardWord(player, HAND, index);
    int owner = card->player;
    int copy = owner + (card->index << 1);
    int toBottom = !onTop;

    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, MOVE_LOCATION(player, HAND, copy & 0x3ff),
            (owner & 1) | (DECK << 1) | (toBottom << 6), 0);
    Ov002_RecordEvent(0x24, 0);
}
