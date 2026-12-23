/* func_02011a08: search-and-return-index. For i in [0, 0x91),
 * call f2(p, f1(i)); if it returns zero, return i. Else return 0
 * after exhausting.
 */

#include <runtime/string_compare.h>

extern char *func_020119e0(int i);

int func_02011a08(void *p) {
    unsigned int i;
    for (i = 0; i < 0x91u; i++) {
        if (strcmp(p, func_020119e0(i)) == 0) return i;
    }
    return 0;
}
