struct Card { unsigned id:13; unsigned rest:19; };
struct Count { unsigned int count; char pad[0x864]; };
extern struct Count data_ov002_022cf180[];
extern char data_ov002_022cf16c[];
extern int func_0202df78(int a, int b);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02250498(int player, int unused, int code) {
    unsigned int i = 0;
    struct Card *e;
    char *base;
    if (data_ov002_022cf180[player & 1].count > i) {
        base = data_ov002_022cf16c + (player & 1) * 0x868;
        e = (struct Card *)(base + 0x418);
        do {
            if (func_0202df78(e->id, code) != 0 && func_ov002_021c33e4(player, player, i) != 0)
                func_ov002_02253458(player, 14, i);
            i++;
            e++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
