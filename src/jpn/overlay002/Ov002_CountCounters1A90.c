/* Ov002_CountCounters1A90: thunk — `Ov002_CountSlotEffects` with r2 = 0x1a90.
 *
 *     ldr ip, =Ov002_CountSlotEffects
 *     ldr r2, =0x1a90
 *     bx  ip
 *
 * 3 insns + 2 pool words = 0x14 bytes. 0x1a90 not encodable as
 * rot-8 immediate, so mwcc loads via pool.
 */

extern int Ov002_CountSlotEffects(int player, int slot, int effectId);

int Ov002_CountCounters1A90(int a, int b) {
    return Ov002_CountSlotEffects(a, b, 0x1a90);
}
