/* func_ov002_0223fc6c: pool-deref 2 fields (f0, f1c) + helper + return 1.
 *
 *     push {r3, lr}
 *     ldr r2, [pool]
 *     ldr r1, [r2, #0x0]
 *     ldr r2, [r2, #0x1c]
 *     bl Ov002_AddTarget(arg, data.f0, data.f1c)
 *     mov r0, #1; pop
 */
struct F0223fd54Pool {
    int f0;
    char pad[0x18];
    int f1c;
};

extern struct F0223fd54Pool gOv002_Battle;
extern void Ov002_AddTarget(int r0, int a, int b);

int func_ov002_0223fc6c(int arg) {
    Ov002_AddTarget(arg, gOv002_Battle.f0, gOv002_Battle.f1c);
    return 1;
}
