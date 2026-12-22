struct Card { unsigned int id : 13; unsigned int rest : 19; };
struct Count { unsigned int count; char pad[0x864]; };
extern char data_ov002_022cf16c[];
extern struct Count data_ov002_022cf180[];
extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02250350(int player) {
    int off;
    unsigned int i = 0;
    off = player & 1;
    off *= 0x868;
    if (*(unsigned int *)(off + (unsigned int)data_ov002_022cf180) > i) {
        struct Card *e;
        char *base = data_ov002_022cf16c + off;
        e = (struct Card *)(base + 0x418);
        do {
            if (func_0202b878(e->id) == 0xf)
                func_ov002_02253458(player, 14, i);
            i++;
            e++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
