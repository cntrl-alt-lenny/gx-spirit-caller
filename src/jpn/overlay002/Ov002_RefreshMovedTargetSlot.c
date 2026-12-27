#include "../game/ov002_duel.h"

typedef struct { u16 side:1; u16 index:4; u16 key:9; u16 rest:2; } Slot;
struct Node { char pad[8]; Slot slots[5]; u16 start; };
extern Slot data_ov002_022ce640[];

void Ov002_RefreshMovedTargetSlot(struct Node *self, int index) {
    Slot *p;
    unsigned n;
    Ov002CardWord *info;
    int side, i;
    if (index < 5) p = &self->slots[index];
    else p = &data_ov002_022ce640[(self->start + index - 5) % 128];
    n = p->index;
    if (n > 10) return;
    info = &data_ov002_022cf08c.players[p->side & 1].slots[n].card;
    if (p->key == info->index * 2 + info->player) return;
    for (side = 0; side < 2; side++) {
        for (i = 0; i <= 10; i++) {
            info = &data_ov002_022cf08c.players[side & 1].slots[i].card;
            if (p->key == info->index * 2 + info->player) {
                p->side = (u16)side;
                p->index = (u16)i;
                return;
            }
        }
    }
}
