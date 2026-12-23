typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;

typedef struct {
    char pad0[0x10];
    unsigned int count;
    char pad14[0x24c];
    Card cards[1];
} Side;

typedef struct {
    unsigned int count;
    char pad[0x864];
} Cnt;

extern Side data_ov002_022cf16c;
extern Cnt data_ov002_022cf17c[];
extern int func_0202e234(int x);
extern int func_0202de9c(int x);
extern int func_0202b8a8(int x);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224e0dc(int side)
{
    unsigned int i = 0;
    Card *p;
    Side *s;
    int k;
    unsigned int id;

    if (!(i < data_ov002_022cf17c[side & 1].count)) {
        return;
    }
    k = 13;
    s = (Side *)((char *)&data_ov002_022cf16c + (side & 1) * 0x868);
    p = s->cards;
    do {
        id = p->id;
        if (func_0202e234(id) != 0 && func_0202de9c(id) == 0 && func_0202b8a8(id) <= 3) {
            func_ov002_02253458(side, k, i);
        }
        i++;
        p++;
    } while (i < s->count);
}
