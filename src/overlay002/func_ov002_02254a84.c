typedef unsigned short u16;
typedef unsigned char u8;
struct Card { unsigned id:13; unsigned rest:19; };
struct Slot {
    struct Card card;
    int pad4;
    u16 h8;
    u16 pad_a;
    int pad_c;
    unsigned f10;
};
struct Player { char pad[0x30]; struct Slot slot[5]; char tail[0x7d4]; };
struct Ctx {
    char pad[0xd0];
    unsigned flags;
    char pad_d4[0xc18];
    int turn;
    char pad_cf0[0x3c];
    unsigned phase;
};
extern struct Ctx data_ov002_022d016c;
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021baca8(int a0, int a1, int a2);
extern int func_ov002_021b30ac(int arg0, int arg1, int arg2);
extern int func_ov002_021bd5f4(int a, int b);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021bae7c(int player, int id, int except);
extern void func_ov002_021de41c(int a, int b, int c);
extern void func_ov002_021df680(int arg0, int arg1);

int func_ov002_02254a84(void)
{
    int a, b;
    int player;

    if ((data_ov002_022d016c.flags & 1) && data_ov002_022d016c.phase < 9) {
        return 0;
    }
    for (a = 0; a < 2; a++) {
        player = data_ov002_022d016c.turn ^ a;
        for (b = 0; b < 5; b++) {
            if (func_ov002_021baca8(player, b, 0x1343)) {
                int src = (u8)player | ((u8)b << 8);
                int mask = 0;
                int p, i;
                for (p = 0; p < 2; p++) {
                    for (i = 0; i < 5; i++) {
                        if (data_ov002_022cf16c[p & 1].slot[i].card.id
                            && data_ov002_022cf16c[p & 1].slot[i].h8
                            && !(((data_ov002_022cf16c[p & 1].slot[i].f10 >> 1) | (data_ov002_022cf16c[p & 1].slot[i].f10 >> 2)) & 1)
                            && !func_ov002_021b30ac(p, i, 0x1343)) {
                            if (func_ov002_021bd5f4(p, i)) {
                                mask |= 1 << (i + p * 16);
                            } else {
                                func_ov002_021d59cc(p, i, src, 9, 0);
                            }
                        }
                    }
                }
                if (mask) {
                    int side = data_ov002_022d016c.turn ^ (func_ov002_021bae7c(data_ov002_022d016c.turn, 0x1343, -1) == 0);
                    func_ov002_021df680(-1, 0x1343);
                    func_ov002_021de41c(side, 0x1343, mask);
                    return 1;
                }
                return 0;
            }
        }
    }
    return 0;
}
