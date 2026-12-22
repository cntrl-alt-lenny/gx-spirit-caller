typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;

typedef struct {
    char pad0[0x14];
    unsigned int count;
    char pad18[0x400];
    Card cards[1];
} Side;

typedef struct {
    unsigned int count;
    char pad[0x864];
} Cnt;

extern Side data_ov002_022cf16c;
extern Cnt data_ov002_022cf180[];
extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8c0(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224df78(int side)
{
    unsigned int i = 0;
    Card *p;
    Side *s;
    int k;

    if (!(i < data_ov002_022cf180[side & 1].count)) {
        return;
    }
    k = 14;
    s = (Side *)((char *)&data_ov002_022cf16c + (side & 1) * 0x868);
    p = s->cards;
    do {
        if (func_0202b878(p->id) == 0x16 && func_0202b8c0(p->id) == 4) {
            func_ov002_02253458(side, k, i);
        }
        i++;
        p++;
    } while (i < s->count);
}
