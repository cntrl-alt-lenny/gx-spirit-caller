#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern void Ov002_RecordEvent(int event, unsigned int details);
typedef struct {
    unsigned int id : 13;
    unsigned int player : 1;
    unsigned int pad : 8;
    unsigned int index : 8;
    unsigned int rest : 2;
} Card;
void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int flag) {
    Card *card = Ov002_GetCardWord(player, HAND, index);
    int side = card->player;
    int copy = side + (card->index << 1);
    int enabled = !flag;
    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, ((copy & 0x3ff) << 6) | ((player & 1) | 0x16),
            (side & 1) | 0x1a | (enabled << 6), 0);
    Ov002_RecordEvent(0x24, 0);
}








