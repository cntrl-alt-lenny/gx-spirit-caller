typedef unsigned int u32;
struct Card { u32 id:13; u32 rest:19; };
extern int func_0202df24(int id, int other);
extern int func_ov002_021bad9c(int player, int id, int except);
extern int func_ov002_021baf88(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern char data_ov002_022cf0a0[];
void func_ov002_0224c9dc(int player, int id) {
    u32 i;
    int off;
    int match;
    if (id == 0x1629) match = 0x1377;
    off = (player & 1) * 0x868;
    i = 0;
    if (*(u32 *)(data_ov002_022cf09c + off) > i) {
        struct Card *p;
        char *base = data_ov002_022cf08c + off;
        p = (struct Card *)(base + 0x260);
        do {
            if (func_0202df24(p->id, match))
                func_ov002_02253370(player, 13, i);
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x10));
    }
    if (func_ov002_021baf88(0x159d)) {
        if (!func_ov002_021bad9c(player, 0x158b, -1)) return;
    }
    i = 0;
    if (*(u32 *)(data_ov002_022cf0a0 + off) > i) {
        struct Card *p;
        char *base = data_ov002_022cf08c + off;
        p = (struct Card *)(base + 0x418);
        do {
            if (func_0202df24(p->id, match))
                func_ov002_02253370(player, 14, i);
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x14));
    }
}

