/* compare_fqdn: compare a host name with a pattern in which '*' stands for the
 * rest of one label (chars_till_end gives the length up to the next '.').
 * Returns 0 on a match. The epilogue after the endless loop (0x02076fa4) is
 * unreachable. */
#include "../game/secure_session.h"

extern int chars_till_end(char *str);

int compare_fqdn(char *str, char *pattern) {
    int a, b;
    int p, c;

    for (;;) {
        while (p = *pattern++, c = *str++, c == p) {
            if (c == 0) {
                return 0;
            }
        }
        if (p != '*') {
            return 1;
        }
        str--;
        a = chars_till_end(str);
        b = chars_till_end(pattern);
        if (b > a) {
            return 1;
        }
        str += a - b;
    }
}
