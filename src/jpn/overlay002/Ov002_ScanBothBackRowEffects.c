#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_ScanBothBackRowEffects(int arg1) {
    while (gOv002_Duel.scanIndex < 10) {
        int id;
        unsigned slot = gOv002_Duel.scanIndex % 5 + 5;
        id = gOv002_Duel.turnPlayer ^ (gOv002_Duel.scanIndex / 5);
        if (Ov002_IsCardActiveAt(id, slot, arg1)) {
            Ov002CardWord *f = &gOv002_Duel.players[id & 1].slots[slot].card;
            unsigned packed = ((unsigned)(id << 31) & 0x80000000) | 0xa200000 | ((slot << 16) & 0x1f0000) | (unsigned short)arg1;
            if (Ov002_TryTriggerEffect(packed, (unsigned short)(f->index * 2 + f->player), 0)) {
                gOv002_Duel.scanIndex++;
                return 0;
            }
        }
        gOv002_Duel.scanIndex++;
    }
    return 1;
}
