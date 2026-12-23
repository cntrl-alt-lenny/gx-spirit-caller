/* func_0201a420: 3-condition predicate — returns 1 iff:
 *   bit 20 of state[0x8f8] is set AND
 *   byte 2 of state[0x8e4] >= 0xf AND
 *   arg == 6
 *
 * 17 ARM instructions, 0x44 bytes.
 *
 * Uses the goto-zero idiom (from #147) to force the explicit-branch
 * shape rather than conditional-execution fold.
 */

extern char *GetSystemWork(void);

int func_0201a420(int arg) {
    char *state;
    unsigned int bit11;
    unsigned int byte2;

    state = GetSystemWork();
    bit11 = ((unsigned int)(*(int *)(state + 0x8f8)) << 20) >> 31;
    if (!bit11) goto zero;
    byte2 = ((unsigned int)(*(int *)(state + 0x8e4)) << 8) >> 24;
    if (byte2 < 0xf) goto zero;
    if (arg == 6) return 1;
zero:
    return 0;
}
