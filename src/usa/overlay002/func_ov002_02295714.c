struct Obj {
    unsigned short pad;
    unsigned short side : 1;
    unsigned short rest : 15;
};

extern char data_ov002_022cf08c[];
extern int Ov002_CountFittingSlots(void *p);
extern int Ov002_CountMonsters(int a);
extern int func_ov002_0227d570(int a, int b);

int func_ov002_02295714(struct Obj *p)
{
    int side = p->side;
    int n = Ov002_CountFittingSlots(p);
    if (*(int *)(data_ov002_022cf08c + ((1 - side) & 1) * 0x868) <= n * 700) {
        return 1;
    }
    if (Ov002_CountMonsters(side) > 1) {
        if (func_ov002_0227d570(p->side, 0) >= 0) {
            return 1;
        }
    }
    return 0;
}
