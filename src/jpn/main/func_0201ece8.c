/* func_0201ece8: family 2 — helper1 + null-check + helper2 + Task_InvokeLocked.
 *
 *     push {r3, r4, r5, lr}
 *     mov r5, r0; mov r0, r1
 *     bl func_0201ecd4(arg1)
 *     movs r4, r0; beq L_zero
 *     mov r1, r5
 *     bl NNS_G2dGetUnpackedCellBank(h, arg0)
 *     cmp r0, #0; mov r0, r4; popne   ; return h if h2 != 0
 *     bl Task_InvokeLocked(h)
 *     L_zero: mov r0, #0; pop
 *
 * Sibling family: 4 picks (0201ece8, 0201ed20, 0201ed58, 0201ed90)
 * with identical shape, different helper2.
 */
extern int func_0201ecd4(int arg1);
extern int NNS_G2dGetUnpackedCellBank(int h, int arg0);
extern void Task_InvokeLocked(int h);

int func_0201ece8(int arg0, int arg1) {
    int h = func_0201ecd4(arg1);
    if (h != 0) {
        if (NNS_G2dGetUnpackedCellBank(h, arg0) != 0) return h;
        Task_InvokeLocked(h);
    }
    return 0;
}
