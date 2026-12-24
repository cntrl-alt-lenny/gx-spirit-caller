typedef unsigned short u16;

struct Obj20dc {
    u16 f0;
    u16 player : 1;
    u16 k : 5;
    u16 _pad : 10;
};

extern int Ov002_CountSlotMatches(int player, int arg);
extern int func_ov002_02280870(int player);

int func_ov002_02291fcc(struct Obj20dc *obj)
{
    int b, a, c, d;
    int sum;

    a = Ov002_CountSlotMatches(obj->player, 0x187c);
    b = Ov002_CountSlotMatches(obj->player, 0x1400);
    c = Ov002_CountSlotMatches(obj->player, 0x1102);
    d = Ov002_CountSlotMatches(obj->player, 0x134a);
    sum = a + (b + (c + d));
    sum -= (obj->k <= 10);

    if (sum > 0) {
        return 0;
    }
    return func_ov002_02280870(obj->player) < 0;
}
