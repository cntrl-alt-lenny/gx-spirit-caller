typedef unsigned int u32;
typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int result; };
struct Global { char pad[0xd44]; int result; };
struct Card { u32 id:13; u32 low:1; u32 pad:8; u32 high:8; u32 end:2; };
extern struct State data_ov002_022ce1a8;
extern struct Global data_ov002_022d008c;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern int data_ov002_022cd664[];
extern int func_0202e1e0(int x);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int func_ov002_021ae434(int a, int b, int c, int d, int e, int f);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_0226afe0(int arg0, int arg1, int arg2);
int func_ov002_022229bc(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (*(u32 *)(data_ov002_022cf09c + (self->player & 1) * 0x868) == 0) return 0;
        if (data_ov002_022cd664[self->player] == 0)
            func_ov002_021af8f0(self->player, 5, self->id, 0);
        return 0x7f;
    case 0x7f:
        if (*(u32 *)(data_ov002_022cf09c + (self->player & 1) * 0x868) < 2) return 0;
        if (data_ov002_022cd664[self->player] == 1) {
            data_ov002_022d008c.result = func_0202e1e0(((struct Card *)(data_ov002_022cf08c + (self->id & 1) * 0x868 + 0x260))->id) == 0;
        } else {
            func_ov002_021ae434(0x126, 0x1b6, 0x1b7, 0, 0, 15);
        }
        return 0x7e;
    case 0x7e:
        data_ov002_022ce1a8.result = data_ov002_022d008c.result;
        func_ov002_0226afe0(1 - self->player, self->id, data_ov002_022d008c.result);
        return 0x7d;
    case 0x7d:
        if (data_ov002_022ce1a8.result != 0) {
            u32 player = self->player;
            u32 flag = player ? 0x8000 : 0;
            struct Card *card = (struct Card *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x260);
            func_ov002_021d46ac((u16)(0x57 | flag), 13, (u16)(card->high * 2 + card->low), 1);
        }
        return 0;
    default:
        return 0;
    }
}

