/* func_02023244: 48-byte struct copy from data_0219a8ac into arg0.
 * Reverse direction of wave-18's func_02023214 (clone-twin).
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   ip, .L_02023270           ; data_0219a8ac (src)
 *     mov   lr, r0                     ; lr = dst
 *     ldmia ip!, {r0, r1, r2, r3}
 *     stmia lr!, {r0, r1, r2, r3}
 *     ldmia ip!, {r0, r1, r2, r3}
 *     stmia lr!, {r0, r1, r2, r3}
 *     ldmia ip,  {r0, r1, r2, r3}
 *     stmia lr,  {r0, r1, r2, r3}
 *     mov   r0, #0x1
 *     ldmia sp!, {r3, pc}
 */

typedef struct {
    unsigned int w[12];
} blob48_02023244_t;

extern struct {
    char pad0[0x3478];
    blob48_02023244_t blob;
} data_02197434;

int func_02023244(blob48_02023244_t *dst) {
    *dst = data_02197434.blob;
    return 1;
}
