/* func_02011a08: search-and-return-index. For i in [0, 0x91),
 * call f2(p, f1(i)); if it returns zero, return i. Else return 0
 * after exhausting.
 */

extern char *func_020119e0(int i);
extern int func_020aae4c(void *a, char *b);

int func_02011a08(void *p) {
    unsigned int i;
    for (i = 0; i < 0x91u; i++) {
        if (func_020aae4c(p, func_020119e0(i)) == 0) return i;
    }
    return 0;
}
