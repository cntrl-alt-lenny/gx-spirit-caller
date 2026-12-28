#include "game/ov002_command_ids.h"

#include "ov002_core.h"

void Ov002_QueueAddSlotEffectForCopy(int copy, int effect, int kindAndParameter, u16 value) {
    Ov002_QueueCommand((u16)(((copy & 1) ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ADD_SLOT_EFFECT),
            (u16)((u8)(copy >> 1) | ((u8)kindAndParameter << 8)), (u16)(effect | 0x8000), value);
}
