/* func_ov002_021d5c58: thunk — tail-call Ov002_QueueLinkSlots with r3=0xa.
 *
 *     ldr ip, =
 *     mov r3, #0xa
 *     bx  ip
 */

extern void Ov002_QueueLinkSlots(int flag, int b, int c, int mode);

void func_ov002_021d5c58(int a, int b, int c) {
    Ov002_QueueLinkSlots(a, b, c, 0xa);
}
