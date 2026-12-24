/* func_0200ada0: tail-call wrapper into File_Load with fixed args (-4, 0).
 *
 *     stmdb sp!, {r3, lr}
 *     mvn   r1, #0x3                     ; r1 = -4
 *     mov   r2, #0x0
 *     bl    File_Load
 *     cmp   r0, #0x0
 *     moveq r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern int File_Load(int a, int b, int c);

int func_0200ada0(int x) {
    int r = File_Load(x, -4, 0);
    if (r == 0) return 0;
    return r;
}
