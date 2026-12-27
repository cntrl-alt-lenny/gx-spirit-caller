#include "game/ov002_command_ids.h"

#include "ov002_core.h"
extern int Ov002_CopyHasEffect(int copy, int effectId);

void Ov002_QueueRemoveSlotEffectForCopy(int copy, int effect, int all) {
    int r = Ov002_CopyHasEffect(copy, effect);
    if (r == 0) {
        return;
    }
    Ov002_QueueCommand((u16)(((copy & 1) ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_SLOT_EFFECT),
            (u16)((u8)(copy >> 1) | 0x100), (u16)(effect | 0x8000), (u16)all);
}
