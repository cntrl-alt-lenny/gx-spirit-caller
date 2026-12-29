#include "game/ov002_command_ids.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"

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
