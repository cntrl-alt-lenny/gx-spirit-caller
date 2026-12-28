extern struct { char _pad[0xd0]; unsigned int f_d0; } data_ov002_022d008c;
struct Ov002Effect;
extern int Ov002_ResolveRedirectEffectTarget(void *effect, void *previous);
extern int Ov002_ResolveRedirectAttackToStoredTarget(void *effect, void *b);

struct S {
    char _pad[4];
    unsigned short f_4_0 : 2;
    unsigned short f_4_2 : 1;
    unsigned short f_4_3 : 13;
    char _pad2[4];
    unsigned short f_a;
};

int Ov002_ResolveShift(struct S *a, struct Ov002Effect *b) {
    unsigned int v;
    if (a->f_4_2) {
        return 0;
    }
    switch (a->f_a) {
    case 1:
        return Ov002_ResolveRedirectEffectTarget(a, b);
    case 2:
        v = data_ov002_022d008c.f_d0;
        if (v & 1) {
            return 0;
        }
        if (((v >> 1) & 1) == 0) {
            return 0;
        }
        return Ov002_ResolveRedirectAttackToStoredTarget(a, b);
    default:
        return 0;
    }
}
