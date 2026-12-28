#include "../game/ov002_duel.h"

typedef struct { u16 side:1; u16 index:4; u16 key:9; u16 rest:2; } Slot;
struct Node { char pad[8]; Slot slots[5]; u16 start; };
extern Slot gOv002_ExtraTargets[];

void Ov002_RefreshMovedTargetSlot(struct Node *self, int index) {
    Slot *p;
    unsigned n;
    Ov002CardWord *info;
    int side, i;
    if (index < 5) p = &self->slots[index];
    else p = &gOv002_ExtraTargets[(self->start + index - 5) % 128];
    n = p->index;
    if (n > 10) return;
    info = &gOv002_Duel.players[p->side & 1].slots[n].card;
    if (p->key == info->index * 2 + info->player) return;
    for (side = 0; side < 2; side++) {
        for (i = 0; i <= 10; i++) {
            info = &gOv002_Duel.players[side & 1].slots[i].card;
            if (p->key == info->index * 2 + info->player) {
                p->side = (u16)side;
                p->index = (u16)i;
                return;
            }
        }
    }
}
