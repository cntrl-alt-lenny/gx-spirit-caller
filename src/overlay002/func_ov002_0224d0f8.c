typedef struct { unsigned int id : 13; unsigned int rest : 19; } Ent;
typedef struct { unsigned int count; char pad[0x864]; } Count;
extern char data_ov002_022cf16c[];
extern Count data_ov002_022cf180[];
extern int func_0202e234(int a);
extern int func_ov002_021b9128(int a, int b);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224d0f8(int player) {
    unsigned int i = 0;
    Ent *p;
    char *base;
    int side = player & 1;
    if (data_ov002_022cf180[side].count > i) {
        base = data_ov002_022cf16c + side * 0x868;
        p = (Ent *)(base + 0x418);
        do {
            int id = p->id;
            if (func_0202e234(id) != 0 && func_ov002_021b9128(id, 1) != 0)
                func_ov002_02253458(player, 14, i);
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
