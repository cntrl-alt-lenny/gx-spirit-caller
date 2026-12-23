/* func_ov002_02253000: for both players, post kind 15 for each entry of the
 * 0x5d0 list whose id maps nonzero and func_ov002_021c988c accepts. */
extern int func_0202e234(int a);
extern int func_ov002_021c988c(int player, int kind, int extra);
extern void func_ov002_02253458(int player, int kind, int idx);

struct Card { unsigned int id : 13; unsigned int rest : 19; };
struct Player {
    char pad0[0x1c];
    unsigned int count;
    char pad1[0x5d0 - 0x20];
    struct Card cards[(0x868 - 0x5d0) / 4];
};
extern struct Player data_ov002_022cf16c[];

void func_ov002_02253000(int player) {
    int p;
    unsigned int j;
    int i;

    for (i = 0; i < 2; i++) {
        p = player ^ i;
        for (j = 0; j < data_ov002_022cf16c[p & 1].count; j++) {
            if (func_0202e234(data_ov002_022cf16c[p & 1].cards[j].id) != 0 &&
                func_ov002_021c988c(p, 15, j) != 0)
                func_ov002_02253458(p, 15, j);
        }
    }
}
