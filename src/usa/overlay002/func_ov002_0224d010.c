typedef struct { unsigned int id : 13; unsigned int rest : 19; } Ent;
typedef struct { unsigned int count; char pad[0x864]; } Count;
extern char data_ov002_022cf08c[];
extern Count data_ov002_022cf0a0[];
extern int func_0202e1e0(int a);
extern int func_ov002_021b9048(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224d010(int player) {
    unsigned int i = 0;
    Ent *p;
    char *base;
    int side = player & 1;
    if (data_ov002_022cf0a0[side].count > i) {
        base = data_ov002_022cf08c + side * 0x868;
        p = (Ent *)(base + 0x418);
        do {
            int id = p->id;
            if (func_0202e1e0(id) != 0 && func_ov002_021b9048(id, 1) != 0)
                func_ov002_02253370(player, 14, i);
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
