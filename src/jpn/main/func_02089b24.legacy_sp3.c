/* func_02089b24: family 4c88563e sibling of 02089aec — same shape,
 * second/third helpers are SND_InvalidateBankData / SND_DestroyBank.
 *
 *     push  {r4, r5, lr}
 *     sub   sp, sp, #0x4
 *     mov   r4, r1               ; b
 *     mov   r1, r2               ; c
 *     mov   r5, r0               ; a
 *     mov   r2, r3               ; d
 *     bl    DisposeCallback        ; (a, c, d)
 *     mov   r0, r5
 *     add   r1, r5, r4           ; a + b
 *     bl    SND_InvalidateBankData        ; (a, a + b)
 *     mov   r0, r5
 *     bl    SND_DestroyBank        ; (a)
 *     add   sp, sp, #0x4
 *     pop   {r4, r5, pc}
 */

extern void DisposeCallback(int a, int c, int d);
extern void SND_InvalidateBankData(int start, int end);
extern void SND_DestroyBank(int a);

void func_02089b24(int a, int b, int c, int d) {
    DisposeCallback(a, c, d);
    SND_InvalidateBankData(a, a + b);
    SND_DestroyBank(a);
}
