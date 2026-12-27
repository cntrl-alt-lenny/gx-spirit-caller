#include "game/ov002_command_ids.h"

#include "ov002_core.h"

void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer, int slot,
        int faceUp, int battlePosition) {
    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY_TO_SLOT,
            (u16)((sourcePlayer & 1) | ((unsigned)(area << 27) >> 26) |
                    ((unsigned)(copy << 22) >> 16)),
            (u16)((targetPlayer & 1) | ((unsigned)(slot << 27) >> 26)),
            (u16)((u8)faceUp | ((u8)battlePosition << 8)));
}
