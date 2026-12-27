#include "../game/ov002_duel.h"

struct Ov002Self {
    u16 id;
    u16 side:1;
    u16 index:5;
    u16 kind:6;
    u16 pad2:4;
    u16 pad4:2;
    u16 flag:1;
    u16 pad4b:3;
    u16 value:9;
    u16 pad4c:1;
};
extern int gOv002_Battle[];

extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
int Ov002_ResolveMirrorWall(struct Ov002Self *self) {
    int row = gOv002_Battle[0];
    int col = gOv002_Battle[7];
    Ov002CardWord *slot;
    if (self->flag) return 0;
    slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->index].card;
    if (self->value != slot->player + (slot->index << 1)) return 0;
    if ((u16)(self->kind + 0xffee) <= 2 && row != self->side && !Ov002_GetSlotLinkKind(row, col, self->side, self->index)) {
        func_ov002_021d5918(self, row, col, (u16)((u8)self->side | ((u8)self->index << 8)), 7, 0);
    }
    return 0;
}
