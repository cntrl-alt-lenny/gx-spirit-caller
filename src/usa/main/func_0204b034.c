/* func_0204b034: 2 helpers + helper3 returns u64 → struct field write.
 *
 *     push  {r4, lr}
 *     bl    helper1
 *     mov   r1, #0
 *     strb  r1, [r0, #429]
 *     bl    helper1
 *     mov   r4, r0
 *     bl    helper3
 *     str   r0, [r4, #504]
 *     str   r1, [r4, #508]
 *     pop   {r4, pc}
 *
 * Brief 241 C-42 sub-shape (struct-returning-u64). The helper3 returns
 * a `long long` which mwcc lowers to a (r0, r1) pair; the two stores
 * at +504/+508 write the low/high halves.
 */
#include "../game/match_record.h"

struct Func0204b0a8Target {
    char pad[421];
    unsigned char f429;
    char pad2[74];
    int f504;
    int f508;
};

extern long long OS_GetTick(void);

void func_0204b034(void) {
    long long v;
    struct Func0204b0a8Target *p;
    DwcMatch_GetWork()->unk1a5 = 0;
    p = (struct Func0204b0a8Target *)DwcMatch_GetWork();
    v = OS_GetTick();
    p->f504 = (int)v;
    p->f508 = (int)(v >> 32);
}
