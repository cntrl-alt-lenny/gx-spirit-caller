/* Ov002_QueueEquipLink: thunk — tail-call Ov002_QueueLinkSlots with r3=0xa.
 *
 *     ldr ip, =
 *     mov r3, #0xa
 *     bx  ip
 */

/* The u16 parameters in the definition add narrowing instructions here. */
extern void Ov002_QueueLinkSlots(int flag, int b, int c, int mode);

void Ov002_QueueEquipLink(int a, int b, int c) {
    Ov002_QueueLinkSlots(a, b, c, 0xa);
}
