typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;

typedef struct {
    char pad0[0x10];
    unsigned int count;
    char pad14[0x24c];
    Card cards[386];
} Side;

typedef struct {
    unsigned int count;
    char pad[0x864];
} Cnt;

extern Side data_ov002_022cf08c[];
extern Cnt data_ov002_022cf09c[];
extern int func_0202e1e0(int x);
extern int func_0202de48(int x);
extern int func_0202b854(int x);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224dff4(int side)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf09c[side & 1].count) {
        do {
            int id = data_ov002_022cf08c[side & 1].cards[i].id;
            if (func_0202e1e0(id) != 0 && func_0202de48(id) == 0 && func_0202b854(id) <= 3)
                func_ov002_02253370(side, 13, i);
            i++;
        } while (i < data_ov002_022cf08c[side & 1].count);
    }
}
