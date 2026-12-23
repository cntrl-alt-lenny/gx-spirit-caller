/* func_02028804 — null-guard + bit2 two-way dispatch + clear (twin of 0x245e8) */
typedef unsigned short u16;

typedef struct Obj28804 {
    int field0;                       /* 0x00 — guarded != 0, cleared at end */
    char _pad[0x19a - 4];            /* up to 0x19a */
    u16 b0:1, b1:1, b2:1;            /* 0x19a — bit 2 tested (<<29>>31) */
} Obj28804;

extern void func_02029458(Obj28804 *p);
extern void func_020298f8(Obj28804 *p);

int func_02028804(Obj28804 *p) {
    if (p->field0 == 0)
        return 0;
    if (p->b2)
        func_02029458(p);
    else
        func_020298f8(p);
    p->field0 = 0;
    return 1;
}
