#include "game/ov002_command_ids.h"

#include "ov002_core.h"

/* Return zero if the slot check blocks the effect. */
int func_ov002_021d5918(struct Ov002Self *arg0, int arg1, int arg2, u16 arg3, u16 arg4, u16 arg5) {
    if (func_ov002_021c1d64(arg0, arg1, arg2) != 0) return 0;
    Ov002_QueueCommand((u16)((arg1 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ADD_SLOT_EFFECT),
                        (u16)((u8)arg2 | ((u8)arg4 << 8)), arg3, arg5);
    return 1;
}
