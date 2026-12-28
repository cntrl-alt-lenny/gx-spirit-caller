/* Ov002_GetSlotLevel: thunk — tail-call Ov002_ComputeSlotLevel with r2=0x0.
 *
 *     ldr ip, =
 *     mov r2, #0x0
 *     bx  ip
 */

extern int Ov002_ComputeSlotLevel(int player, int slot, int baseOnly);

int Ov002_GetSlotLevel(int player, int slot) {
    return Ov002_ComputeSlotLevel(player, slot, 0);
}
