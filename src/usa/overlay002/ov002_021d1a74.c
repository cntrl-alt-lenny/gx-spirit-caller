/* func_ov002_021d1a74: zero a slot in a global struct —
 * `data_ov002_022ce870[0x80c] = 0;`.
 */

extern char data_ov002_022ce870[];

void func_ov002_021d1a74(void) {
    *(int *)(data_ov002_022ce870 + 0x80c) = 0;
}
