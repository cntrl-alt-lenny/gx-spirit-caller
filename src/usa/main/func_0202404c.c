/* func_0202404c: identical-asm sibling of func_02021c68 — load-clear-
 * and-test. Different call-site, same shape, different .c required so
 * delinks gets a separate symbol.
 */

int func_0202404c(int *p) {
    if (*p == 0) return 0;
    *p = 0;
    return 1;
}
