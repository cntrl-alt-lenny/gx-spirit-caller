typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;

typedef struct {
    char pad0[0x14];
    unsigned int count;
    char pad18[0x400];
    Card cards[276];
} Side;

typedef struct {
    unsigned int count;
    char pad[0x864];
} Cnt;

extern Side data_ov002_022cf08c[];
extern Cnt data_ov002_022cf0a0[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224de90(int side)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf0a0[side & 1].count) {
        do {
            if (func_0202b824(data_ov002_022cf08c[side & 1].cards[i].id) == 0x16 &&
                func_0202b86c(data_ov002_022cf08c[side & 1].cards[i].id) == 4)
                func_ov002_02253370(side, 14, i);
            i++;
        } while (i < data_ov002_022cf08c[side & 1].count);
    }
}
