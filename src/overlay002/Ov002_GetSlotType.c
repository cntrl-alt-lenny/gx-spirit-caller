/* Ov002_GetSlotType: thunk — tail-call Ov002_GetSlotTypeExceptSerial with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int Ov002_GetSlotTypeExceptSerial(int player, int slot, int exclude);

int Ov002_GetSlotType(int player, int slot) {
    return Ov002_GetSlotTypeExceptSerial(player, slot, ~0x0);
}
