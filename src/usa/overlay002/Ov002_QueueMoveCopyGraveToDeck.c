#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Card_IsFusion(int id);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern void Ov002_RecordEvent(int event, unsigned int details);

int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag) {
    int type;
    if (Ov002_FindInGrave(player, copy) >= 0) {
        type = Card_IsFusion(data_ov002_022cf08c.records[copy].id) ? 12 : 13;
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
            ((copy & 0x3ff) << 6) | ((player & 1) | 0x1c),
            (player & 1) | ((type & 0x1f) << 1) | ((flag == 0) << 6), 0);
        Ov002_RecordEvent(0x24, 0);
        return 1;
    }
    return 0;
}
