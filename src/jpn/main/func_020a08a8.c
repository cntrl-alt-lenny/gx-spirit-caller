/* func_020a08a8: returns 1 iff `1 <= arg <= 0xf` (unsigned), else 0.
 *
 * Same shape as func_0201909c but with unsigned compares (`blo`/`movls`
 * instead of `blt`/`movle`).
 */

int func_020a08a8(unsigned int x) {
    if (x >= 1 && x <= 0xf) return 1;
    return 0;
}
