#include "../game/ov002_ai.h"

extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);

int Ov002_AiCanEvadeTargetBySetting(Ov002Effect *effect, Ov002Effect *previous) {
    int pair, side, slot;
    int result;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->targetCount == 1) {
        pair = Ov002_GetTargetSlot(previous, 0);
        if ((u8)((u16)pair >> 8) <= 10) {
            pair = Ov002_GetTargetSlot(previous, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (Ov002_EffectFitsSlot(effect, side, slot)) {
                u16 save1 = DUEL.players[side & 1].slots[slot].faceUp;
                u16 save2 = DUEL.players[side & 1].slots[slot].battlePosition;
                DUEL.players[side & 1].slots[slot].faceUp = 0;
                DUEL.players[side & 1].slots[slot].battlePosition = 1;
                result = Ov002_EffectFitsSlot(previous, side, slot);
                DUEL.players[side & 1].slots[slot].faceUp = save1;
                DUEL.players[side & 1].slots[slot].battlePosition = save2;
                if (!result) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
