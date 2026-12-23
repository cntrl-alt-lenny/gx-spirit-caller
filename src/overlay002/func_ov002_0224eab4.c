struct Card { unsigned int id:13; unsigned int rest:19; };
struct Player { char pad0[0x14]; unsigned int count; char pad1[0x400]; struct Card cards[1]; char pad2[0x868 - 0x41c]; };
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf180[];
extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224eab4(int player) {
    unsigned int i;
    struct Card *c;
    struct Player *p;

    i = 0;
    if (*(unsigned int *)(data_ov002_022cf180 + (player & 1) * 0x868) <= i)
        return;
    p = &data_ov002_022cf16c[player & 1];
    c = p->cards;
    do {
        if (func_0202b878(c->id) == 0xb)
            func_ov002_02253458(player, 0xe, i);
        i++;
        c++;
    } while (i < p->count);
}
