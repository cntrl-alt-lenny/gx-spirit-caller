#include "game/ov002_duel.h"

struct Ov002Self;
extern int func_ov002_021ae664(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int func_ov002_021d5a08(struct Ov002Self *, int, int, u16, u16, u16);
extern void func_ov002_0226b22c(int, int, int, int);

extern char data_ov002_022ce288[];
extern int gOv002_Battle[];
extern int data_ov002_022cd744[];

struct Input {
    u16 a;
    u16 player:1, slot:5, kind:6, rest:4;
    u16 b:2, blocked:1, c:3, id:9, d:1;
    char pad[14];
    int value;
};
int Ov002_ResolveFairyBox(struct Input *self) {
    unsigned int slot, player;
    if (self->blocked) return 0;
    slot = self->slot;
    player = self->player;
    if (self->id != (data_ov002_022cf16c.players[player & 1].slots[slot].card.index * 2 + data_ov002_022cf16c.players[player & 1].slots[slot].card.player)) return 0;
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (self->kind != 0x12) return 0;
        if (self->value == 0) return 0;
        if (gOv002_Battle[0] == player) return 0;
        if (data_ov002_022cd744[player] == 1) {
            data_ov002_022cf16c.dialogResult = Ov002_Random(2);
        } else {
            func_ov002_021ae664(0x38);
        }
        return 0x7f;
    case 0x7f:
        func_ov002_0226b22c(player, slot, 1, data_ov002_022cf16c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf16c.replyValues[1]) {
            func_ov002_021d5a08((struct Ov002Self *)self, gOv002_Battle[0], gOv002_Battle[7], (u16)((u8)player | ((u8)slot << 8)), 7, 0);
        }
        return 0xa;
    default:
        return 0;
    }
}
