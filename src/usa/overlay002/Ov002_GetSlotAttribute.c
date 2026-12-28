/* Ov002_GetSlotAttribute: thunk — tail-call Ov002_GetSlotAttributeWithPriority with r2=0x0.
 *
 *     ldr ip, =
 *     mov r2, #0x0
 *     bx  ip
 */

extern int Ov002_GetSlotAttributeWithPriority(int player, int slot, int *serialOut);

int Ov002_GetSlotAttribute(int a, int b) {
    return Ov002_GetSlotAttributeWithPriority(a, b, 0x0);
}
