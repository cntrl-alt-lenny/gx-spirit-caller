typedef unsigned int u32;
typedef struct { u32 id : 13; u32 rest : 19; } Card;

struct Player { char pad0[0x1c]; u32 n; char pad1[0x5b0]; Card cards[0xa6]; };

extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf188[];
extern int func_ov002_021b91f8(int *a, int *b);
extern int func_ov002_021c30bc(u32 a, u32 i);

int func_ov002_021c3150(int player, int *card)
{
    u32 i = 0;

    if (i < *(u32 *)(data_ov002_022cf188 + (player & 1) * 0x868)) {
        Card *c;
        struct Player *p = &data_ov002_022cf16c[player & 1];
        c = p->cards;
        do {
            if (func_ov002_021b91f8((int *)c, card))
                return func_ov002_021c30bc(player, i);
            i++;
            c++;
        } while (i < p->n);
    }
    return 0;
}
