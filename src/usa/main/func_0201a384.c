/* func_0201a384: predicate — returns 1 iff (arg == 0 AND byte-2 of
 * state[0x8e4] >= 15), else 0. Classic "zero arg + high-enough level"
 * check.
 *
 * 13 ARM instructions, 0x34 bytes.
 *
 * Uses the goto-zero idiom (learned in #147) to force the explicit
 * branch-to-tail rather than mwcc's preferred conditional-execution
 * fold.
 */

extern char *GetSystemWork(void);

int func_0201a384(int arg) {
    char *state;

    state = GetSystemWork();
    if (arg != 0) goto zero;
    {
        unsigned int v = *(int *)(state + 0x8e4);
        unsigned int byte2 = (v << 8) >> 24;
        if (byte2 >= 0xf) return 1;
    }
zero:
    return 0;
}
