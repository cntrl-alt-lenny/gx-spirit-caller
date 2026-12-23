/* func_ov010_021b2764: tail-call thunk into Fill32.
 *
 * Three-arg adapter: caller passes `x` in r0, this routes it to
 * `Fill32(0, x, 36)` via tail-call.
 */

extern int Fill32(int zero_tag, int x, int sz);

int func_ov010_021b2764(int x) {
    return Fill32(0, x, 0x24);
}
