/* func_0200b1a0 — setup call then counted add-loop over stride-8 elements (low word).
   add r0,r5,r0 => addend-first (commutative): write 'addend + e->v'. */

#include <nitro/mi.h>

struct E8 { int v; int hi; };   /* 8-byte stride */

int func_0200b1a0(struct E8 *base, int a1, int addend, unsigned count)
{
    unsigned i;
    MIi_CpuCopyFast(a1, base, count * 8);
    for (i = 0; i < count; i++) {
        int v = addend;
        v += base[i].v;
        base[i].v = v;
    }
    return 1;
}
