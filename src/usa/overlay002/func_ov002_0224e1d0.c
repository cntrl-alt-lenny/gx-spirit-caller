typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;
typedef struct {
    char pad0[0x10];
    unsigned int count;
} Side;
typedef struct {
    unsigned int count;
    char pad[0x864];
} Cnt;
extern Side data_ov002_022cf08c[];
extern Cnt data_ov002_022cf09c[];
extern int func_0202e1e0(int x);
extern unsigned int func_0202b854(int id);
extern int func_0202de48(int unused0);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224e1d0(int side)
{
    unsigned int i = 0;
    Card *p;
    Side *s;
    int k;
    unsigned int id;
    if (!(i < data_ov002_022cf09c[side & 1].count)) {
        return;
    }
    k = 13;
    s = (Side *)((char *)data_ov002_022cf08c + (side & 1) * 0x868);
    p = (Card *)((char *)s + 0x260);
    do {
        id = p->id;
        if (func_0202e1e0(id) != 0 && (int)func_0202b854(id) <= 2 && func_0202de48(id) == 0) {
            if (func_ov002_021ca360(side, id) != 0) {
                func_ov002_02253370(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < s->count);
}
