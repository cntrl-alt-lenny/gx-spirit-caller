/* func_02077018: compare a host name with a pattern in which '*' stands for the
 * rest of one label (func_02077094 gives the length up to the next '.').
 * Returns 0 on a match. The epilogue after the endless loop (0x0207708c) is
 * unreachable. */
extern int func_02077094(char *str);

int func_02077018(char *str, char *pattern) {
    int a, b;
    int p, c;
    for (;;) {
        while (p = *pattern++, c = *str++, c == p) {
            if (c == 0) return 0;
        }
        if (p != '*') return 1;
        str--;
        a = func_02077094(str);
        b = func_02077094(pattern);
        if (b > a) return 1;
        str += a - b;
    }
}
