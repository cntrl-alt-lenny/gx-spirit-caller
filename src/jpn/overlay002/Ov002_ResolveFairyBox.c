#include "../game/ov002_duel.h"

struct Ov002Self;
extern int Ov002_AskForCoinChoice(int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int func_ov002_021d5918(struct Ov002Self *, int, int, u16, u16, u16);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);

extern char data_ov002_022ce1a8[];
extern int gOv002_Battle[];
extern int data_ov002_022cd664[];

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
    if (self->id != (data_ov002_022cf08c.players[player & 1].slots[slot].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[slot].card.player)) return 0;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (self->kind != 0x12) return 0;
        if (self->value == 0) return 0;
        if (gOv002_Battle[0] == player) return 0;
        if (data_ov002_022cd664[player] == 1) {
            data_ov002_022cf08c.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(player, slot, 1, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.replyValues[1]) {
            func_ov002_021d5918((struct Ov002Self *)self, gOv002_Battle[0], gOv002_Battle[7], (u16)((u8)player | ((u8)slot << 8)), 7, 0);
        }
        return 0xa;
    default:
        return 0;
    }
}
