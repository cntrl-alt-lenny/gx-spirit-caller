typedef unsigned short u16;
typedef unsigned char u8;
struct Ov002Self;
extern int func_ov002_021ae584(int x);
extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021d5918(struct Ov002Self *, int, int, int, u16, u16);
extern void func_ov002_0226b13c(int, int, int, int);
extern char data_ov002_022cf08c[];
extern char data_ov002_022ce1a8[];
extern int data_ov002_022cd314[];
extern int data_ov002_022cd664[];
extern char data_ov002_022d008c[];
extern char data_ov002_022d0d8c[];
struct Input {
    u16 a;
    u16 player:1, slot:5, kind:6, rest:4;
    u16 b:2, blocked:1, c:3, id:9, d:1;
    char pad[14];
    int value;
};
struct Card { unsigned int a:13, flag:1, b:8, id:8, c:2; };
int func_ov002_0221c700(struct Input *self) {
    unsigned int slot, player;
    if (self->blocked) return 0;
    slot = self->slot;
    player = self->player;
    if (self->id != (((struct Card *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30 + slot * 20))->id * 2 + ((struct Card *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30 + slot * 20))->flag)) return 0;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (self->kind != 0x12) return 0;
        if (self->value == 0) return 0;
        if (data_ov002_022cd314[0] == player) return 0;
        if (data_ov002_022cd664[player] == 1) {
            *(unsigned int *)(data_ov002_022d008c + 0xd44) = func_ov002_021afff0(2);
        } else {
            func_ov002_021ae584(0x38);
        }
        return 0x7f;
    case 0x7f:
        func_ov002_0226b13c(player, slot, 1, *(int *)(data_ov002_022d008c + 0xd44));
        return 0x7e;
    case 0x7e:
        if (*(u16 *)(data_ov002_022d0d8c + 0xb2)) {
            func_ov002_021d5918((struct Ov002Self *)self, data_ov002_022cd314[0], data_ov002_022cd314[7], (u16)((u8)player | ((u8)slot << 8)), 7, 0);
        }
        return 0xa;
    default:
        return 0;
    }
}



