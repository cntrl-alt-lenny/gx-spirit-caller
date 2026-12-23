typedef struct { int key; int val; int pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
extern int func_0202160c(Obj *o, int key, int idx);
/* These thunks forward r1/r2 and r0 despite their incomplete C definitions. */
extern int func_0202165c(void *p, int idx, unsigned int v);
extern int func_02021668(void *p, int idx);
int func_ov021_021ab8f0(void *o) {
    int index = *(int *)((char *)o + 0x48);
    int base = *(int *)((char *)o + 0x44);
    void *p;
    int flags;
    index = (index + 1) * 5;
    p = (void *)func_0202160c(*(Obj **)o, 3, index + base);
    flags = func_02021668(p, 0) | 0x82;
    func_0202165c(p, 0, flags);
    return 1;
}
