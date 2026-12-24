typedef unsigned short u16;
typedef unsigned int u32;
extern char data_ov002_022cf09c[];
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_0223f5dc(void *p);
extern int Ov002_CountListableCards(int a, int b, int c);

typedef struct {
    u16 id;
    u16 player : 1;
    u16 a : 5;
    u16 type : 6;
    u16 b : 4;
    u32 pad[4];
    u32 c0 : 9;
    u32 f9 : 1;
    u32 lvl : 4;
    u32 c2 : 2;
    u32 f16 : 1;
    u32 c3 : 2;
    u32 k : 4;
    u32 c4 : 9;
} Card;

int func_ov002_0220a778(Card *c) {
    if (Ov002_CanSpecialSummon(c->player) == 0)
        return 0;
    if (*(int *)(data_ov002_022cf09c + (c->player & 1) * 0x868) == 0) {
        if (Ov002_CountListableCards(c->player, c->id, func_ov002_0223f5dc(c)) == 0)
            return 0;
    }
    if (c->type == 0x16 && c->f9 == c->player && c->lvl <= 4 && c->f16
        && c->k == 0xe)
        return 1;
    return 0;
}
