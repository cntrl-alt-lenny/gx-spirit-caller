#include "../game/ov002_duel.h"

struct F2 { u16 player:1; u16 idx:5; u16 rest:10; };
struct F4 { u16 pad:6; u16 field:9; u16 top:1; };
struct Node { u16 id; struct F2 f2; struct F4 f4; };

extern struct State { char pad[0x5a8]; int mode; } data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern u32 *func_ov002_021aff6c(int id);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern int func_ov002_0223f5dc(struct Node *self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
int func_ov002_0222a6b8(struct Node *self) {
    Ov002CardWord *slot;
    int idx, field, r;
    u32 i;
    idx = self->f2.idx;
    field = self->f4.field;
    slot = &data_ov002_022cf08c.players[self->f2.player & 1].slots[idx].card;
    if (field != slot->index * 2 + slot->player) return 0;
    if (data_ov002_022cf08c.players[self->f2.player & 1].slots[idx].active == 0) return 0;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        if (Ov002_CanRemoveFromGrave(self->f2.player, self->f2.player) == 0) return 0;
        r = func_ov002_0223f5dc(self);
        if (Ov002_ListCards(self->f2.player, self->id, r) == 0) return 0;
        func_ov002_021ae320(self->f2.player, 0x56);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(self->f2.player, 0x29, self->id, 0);
        return 0x7e;
    case 0x7e:
        for (i = 0; i < data_ov002_022cf08c.dialogResult; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->f2.player, func_ov002_021aff6c(i + 1), 0);
        }
        Ov002_QueueAddSlotEffect(self->f2.player, self->f2.idx, self->id, 0x12, (u16)(data_ov002_022cf08c.dialogResult * 0x12c));
        return 0;
    }
    return 0;
}
