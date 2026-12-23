typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;
typedef struct {
    char pad0[0xc];
    unsigned int count;
} Side;
typedef struct {
    unsigned int count;
    char pad[0x864];
} Cnt;
extern Side data_ov002_022cf08c[];
extern Cnt data_ov002_022cf098[];
extern int func_0202e1e0(int x);
extern int func_ov002_021b9048(int a, int b);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224e6a4(int side)
{
    unsigned int i = 0;
    Card *p;
    Side *s;
    int k;
    unsigned int id;
    if (!(i < data_ov002_022cf098[side & 1].count)) {
        return;
    }
    k = 11;
    s = (Side *)((char *)data_ov002_022cf08c + (side & 1) * 0x868);
    p = (Card *)((char *)s + 0x120);
    do {
        id = p->id;
        if (func_0202e1e0(id) != 0 && func_ov002_021b9048(id, 3) != 0 && func_ov002_021ca360(side, id) != 0) {
            func_ov002_02253370(side, k, i);
        }
        i++;
        p++;
    } while (i < s->count);
}
