/* func_020a6a3c: pattern N1 — sub-shape 2 with trailing helper.
 *
 *     push  {r3, lr}
 *     mov   r0, #1
 *     bl    helper1
 *     ldr   r1, [pc, #12]
 *     mov   r0, #1
 *     str   r0, [r1, #12]
 *     bl    helper2
 *     pop   {r3, pc}
 *
 * Catalogued as NEW gotcha 12.
 */
struct Func020a6b30PoolStruct {
    char pad[12];
    int f12;
};
extern struct Func020a6b30PoolStruct data_021a9e50;
extern void func_020aabb8(int x);
extern void func_020a6a60(int x);

void func_020a6a3c(void) {
    func_020aabb8(1);
    data_021a9e50.f12 = 1;
    func_020a6a60(1);
}
