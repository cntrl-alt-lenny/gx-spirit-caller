typedef unsigned short u16;
typedef unsigned int u32;

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int phase; };
struct Card { u32 id:13; u32 flag:1; u32 rest:8; u32 value:8; u32 tail:2; };
struct Player {
    char pad[0xc];
    u32 count;
    char pad10[0x110];
    struct Card cards[60];
    char tail[0x658];
};
struct Count { u32 count; char pad[0x864]; };

extern struct State data_ov002_022ce288;
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf178[];
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
/* The 0x7f path forwards r1 as in func_ov002_02232b60. */
extern int func_ov002_02214720(void *x, int arg);
extern void func_ov002_0226aef0(int a, int b, int c, int d);

int func_ov002_0222fa9c(struct Self *self, int arg) {
    struct Card *card;
    u32 i;

    switch (data_ov002_022ce288.phase) {
    case 0x80:
        i = 0;
        if (i < data_ov002_022cf178[self->side & 1].count) {
            do {
                card = &data_ov002_022cf16c[(u32)self->side & 1].cards[i];
                if (func_ov002_021b3fd8(self->side, 11, 0x12a1, card->value * 2 + card->flag) == 0) {
                    func_ov002_0226aef0(self->side, 1, 0, 0);
                    return 0x7f;
                }
                i++;
            } while (i < data_ov002_022cf16c[self->side & 1].count);
        }
        return 0;
    case 0x7f:
        return func_ov002_02214720(self, arg);
    default:
        return 0;
    }
}
