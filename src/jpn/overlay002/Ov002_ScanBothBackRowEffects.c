#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int id);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_ScanBothBackRowEffects(int arg1) {
    while (data_ov002_022cf08c.scanIndex < 10) {
        int id;
        unsigned slot = data_ov002_022cf08c.scanIndex % 5 + 5;
        id = data_ov002_022cf08c.turnPlayer ^ (data_ov002_022cf08c.scanIndex / 5);
        if (Ov002_IsCardActiveAt(id, slot, arg1)) {
            Ov002CardWord *f = &data_ov002_022cf08c.players[id & 1].slots[slot].card;
            unsigned packed = ((unsigned)(id << 31) & 0x80000000) | 0xa200000 | ((slot << 16) & 0x1f0000) | (unsigned short)arg1;
            if (Ov002_TryTriggerEffect(packed, (unsigned short)(f->index * 2 + f->player), 0)) {
                data_ov002_022cf08c.scanIndex++;
                return 0;
            }
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
