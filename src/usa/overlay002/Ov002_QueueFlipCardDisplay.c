#include "game/ov002_command_ids.h"

struct slot {
    unsigned int id : 13;
};
extern char data_ov002_022cf08c[];
extern void Ov002_QueueCommand(unsigned short command, unsigned short b,
                               unsigned short c, unsigned short d);

void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp) {
    char *base = data_ov002_022cf08c + (player & 1) * 0x868;
    if (((struct slot *)(base + slot * 20 + 48))->id == 0) {
        return;
    }
    Ov002_QueueCommand((unsigned short)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FLIP_CARD),
            (unsigned short)slot, (unsigned short)faceUp, 8);
}
