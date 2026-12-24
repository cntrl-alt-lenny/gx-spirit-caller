typedef struct { unsigned int id : 13; unsigned int rest : 19; } Obj;

extern int func_ov002_021b41e8(Obj *p, int v);
extern int Ov002_IsCardProhibited(int a, int b);

int Ov002_GetBattleCardIdBeforeAliases(Obj *p) {
    int v = p->id;
    switch (v) {
    case 0x1a74:
        v = func_ov002_021b41e8(p, v);
        if (v == -1 || Ov002_IsCardProhibited(v, -1) != 0) {
            return 0x1a74;
        }
        break;
    }
    return v;
}
