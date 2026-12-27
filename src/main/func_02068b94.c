/* func_02068b94: C-42 — deref + field+helper + zero + helper.
 *
 *   push {r4, lr}; ldr r4, [r0]
 *   ldr r0, [r4, #24]; bl GsHash_FreeTable
 *   mov r1, #0; mov r0, r4; str r1, [r4, #24]
 *   bl GsMem_Free; pop
 */

struct F02068b94_X {
    char pad[24];
    int f24;
};

extern void GsHash_FreeTable(int self);
extern void GsMem_Free(struct F02068b94_X *block);

void func_02068b94(struct F02068b94_X **pp) {
    struct F02068b94_X *p = *pp;
    GsHash_FreeTable(p->f24);
    p->f24 = 0;
    GsMem_Free(p);
}
