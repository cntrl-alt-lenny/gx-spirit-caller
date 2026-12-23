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

extern Side data_ov002_022cf16c[];
extern Cnt data_ov002_022cf180[];
extern int func_0202de9c(int unused0);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224e490(int side)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf180[side & 1].count) {
        do {
            if (func_0202de9c(data_ov002_022cf16c[side & 1].cards[i].id) == 0)
                func_ov002_02253458(side, 14, i);
            i++;
        } while (i < data_ov002_022cf16c[side & 1].count);
    }
}
