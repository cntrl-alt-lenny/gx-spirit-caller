#include "../game/ov002_effect_steps.h"

extern int Ov002_IsZoneFreeIncludingBattle(int side, int idx);
extern void Ov002_QueueCommand(u16 command, u16, u16, u16);

int Ov002_ResolveMoveSelfToAdjacentZone(Ov002Effect *effect) {
    Ov002CardWord *slot = &SLOT(effect->player, effect->slot).card;
    int idx;

    if (effect->copy != COPY_AT(slot)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    if (effect->unk7 != 0) {
        idx = (effect->targets[0] >> 8) & 0xff;
        if (Ov002_IsZoneFreeIncludingBattle(effect->player, idx) != 0) {
            Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_MOVE_SLOT), (u16)((u8)effect->player | ((u8)effect->slot << 8)),
                    (u16)((u8)effect->player | ((u8)idx << 8)), 0);
        }
    }
    return 0;
}
