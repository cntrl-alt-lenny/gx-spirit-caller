/* func_ov004_021da874: family 967f3c53 sibling of 021cbf60 — same
 * shape, second helper is func_ov004_021d9fc4.
 *
 *     push  {r3, lr}
 *     add   r0, r0, #0xb6
 *     add   r0, r0, #0x300        ; r0 = index + 0x3b6
 *     bl    func_0202c0c0
 *     mov   r1, r0
 *     mov   r0, #0x0
 *     mov   r2, #0x80
 *     bl    func_ov004_021d9fc4   ; (0, func_0202c0c0(index+0x3b6), 0x80)
 *     pop   {r3, pc}
 */

extern char *func_0202c0c0(int id);
extern void func_ov004_021d9fc4(int a, char *b, int c);

void func_ov004_021da874(int index) {
    func_ov004_021d9fc4(0, func_0202c0c0(index + 0x3b6), 0x80);
}
