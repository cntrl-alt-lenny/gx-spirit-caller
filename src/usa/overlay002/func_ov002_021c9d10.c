/* func_ov002_021c9d10: helper-call + bool-inverse. Returns 1 iff helper
 * returns 0.
 */

extern int func_ov002_021b3dec(int a, int b, int c);

int func_ov002_021c9d10(int arg) {
    return func_ov002_021b3dec(arg, 0xb, 0x1a1b) == 0;
}
