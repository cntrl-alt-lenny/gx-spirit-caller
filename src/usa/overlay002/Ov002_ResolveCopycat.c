#include "../game/ov002_duel.h"
#include "../game/ov002_core.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveCopycat(Ov002Effect *effect) {
    int pair;
    int info[11];
    Ov002Slot *entry = &gOv002_Duel.players[effect->player & 1].slots[effect->slot];
    if (effect->copy != entry->card.index * 2 + entry->card.player) {
        return 0;
    }
    if (gOv002_Duel.players[effect->player & 1].slots[effect->slot].active == 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &pair)) {
        int side = (u8)pair;
        int row = (u8)((u16)pair >> 8);
        if (gOv002_Duel.players[side & 1].slots[row].card.id &&
            gOv002_Duel.players[side & 1].slots[row].active) {
            int a, b;
            Ov002_ComputeCardStats(side, row, (Ov002CardStats *)info);
            a = info[8];
            if (a > 0xffff) {
                a = 0xffff;
            }
            b = info[7];
            if (b > 0xffff) {
                b = 0xffff;
            }
            Ov002_QueueSetSlotCounter(effect->player, effect->slot, (u16)b | ((u16)a << 16));
        }
    }
    return 0;
}
