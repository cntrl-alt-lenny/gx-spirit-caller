#include "../game/ov002_command.h"

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* Both locations are an Ov002MoveLocation: player, area << 1, copy or index << 6. */
void Ov002_QueueMoveCopyRemovedToGrave(u32 player, u32 copy) {
    u32 side = player & 1;

    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, (u16)(((copy & 0x3ff) << 6) | (side | (REMOVED << 1))),
            ((1 << 6) | (GRAVE << 1)) | side, 0);
}
