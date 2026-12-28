#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_ScanPlayerMonsterEffects(int player, int arg1) {
    while (gOv002_Duel.scanIndex < 5) {
        unsigned slot = gOv002_Duel.scanIndex;
        if (Ov002_IsCardActiveAt(player, slot, arg1)) {
            Ov002CardWord *f = &gOv002_Duel.players[player & 1].slots[slot].card;
            unsigned short id = f->index * 2 + f->player;
            unsigned packed = ((unsigned)(player << 31) & 0x80000000) | 0xa200000 | ((slot << 16) & 0x1f0000) | (unsigned short)arg1;
            if (Ov002_TryTriggerEffect(packed, id, 0)) {
                gOv002_Duel.scanIndex++;
                return 0;
            }
        }
        gOv002_Duel.scanIndex++;
    }
    return 1;
}
