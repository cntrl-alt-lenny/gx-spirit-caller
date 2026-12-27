#include "game/ov002_command_ids.h"

extern int Ov002_ShouldOpenHand(int player);
extern int Ov002_IsHandOpen(int player);
extern void Ov002_QueueCommand(unsigned short command, unsigned short packed,
                               unsigned short z0, unsigned short z1);

void Ov002_QueueSetHandOpen(int player, int open) {
    int desired;
    if (open == 0) {
        desired = Ov002_ShouldOpenHand(player);
    } else {
        desired = open;
    }
    {
        int current = Ov002_IsHandOpen(player);
        if (desired == current) {
            return;
        }
        {
            unsigned short tag =
                    (unsigned short)(((player ? DUEL_CMD_PLAYER_BIT : 0)) | DUEL_CMD_SET_HAND_OPEN);
            Ov002_QueueCommand(tag, (unsigned short)desired, 0, 0);
        }
    }
}
