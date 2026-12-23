/* func_02027144 — null-guard + bit2 bitfield test + conditional invoke + clear */
typedef unsigned short u16;

typedef struct Obj27144 {
    int field0;                       /* 0x00 — guarded != 0, cleared at end */
    char _pad[0xde - 4];              /* up to 0xde */
    u16 b0:1, b1:1, b2:1;            /* 0xde — bit 2 tested (<<29>>31) */
} Obj27144;                          /* sizeof = 0xe0 */

extern void func_02027ddc(Obj27144 *p);

int func_02027144(Obj27144 *p) {
    if (p->field0 == 0)
        return 0;
    if (p->b2)
        func_02027ddc(p);
    p->field0 = 0;
    return 1;
}
