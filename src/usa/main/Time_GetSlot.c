/* Time_GetSlot: arithmetic right shift by 4 — `x >> 4` (signed).
 *
 *     mov r0, r0, asr #0x4
 *     bx  lr
 */

int Time_GetSlot(int x) { return x >> 4; }
