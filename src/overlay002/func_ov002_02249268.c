typedef unsigned int u32;

struct Card { u32 id:13; u32 rest:19; };

struct Player {
    char pad00[0x14];
    u32 count;
    char pad18[0x418 - 0x18];
    struct Card cards[(0x868 - 0x418) / 4];
};

extern struct Player data_ov002_022cf16c[2];
extern int func_0202e234(int x);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02249268(int player) {
    int j;
    int i;
    int side;
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (j = 0; j < data_ov002_022cf16c[side & 1].count; j++) {
            if (func_0202e234(data_ov002_022cf16c[side & 1].cards[j].id)
                && func_ov002_021c33e4(player, side, j)) {
                func_ov002_02253458(side, 0xe, j);
            }
        }
    }
}
