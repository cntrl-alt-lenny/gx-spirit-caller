/* func_ov004_021cbf60: family 967f3c53 — draw text
 * 0x3b6 or 0x3b7 through func_ov004_021cb63c(0, ret, 0x80).
 *
 *     push  {r3, lr}
 *     add   r0, r0, #0xb6
 *     add   r0, r0, #0x300        ; r0 = on + 0x3b6
 *     bl    func_0202c0c0
 *     mov   r1, r0
 *     mov   r0, #0x0
 *     mov   r2, #0x80
 *     bl    func_ov004_021cb63c   ; (0, func_0202c0c0(on+0x3b6), 0x80)
 *     pop   {r3, pc}
 */

extern int func_0202c0c0(int id);
extern void func_ov004_021cb63c(int a, int b, int c);

void func_ov004_021cbf60(int on) {
    func_ov004_021cb63c(0, func_0202c0c0(on + 0x3b6), 0x80);
}
