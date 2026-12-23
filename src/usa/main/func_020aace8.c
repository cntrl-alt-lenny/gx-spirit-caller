/* func_020aace8: signed-byte strlen — counts bytes until the
 * NUL terminator.
 *
 * `ldrsb` (signed byte load) is mwcc's emit when the source pointer
 * is `char *` with `-char signed` (the project default).
 */

int func_020aace8(const char *s) {
    int n = -1;
    do {
        n++;
    } while (*s++);
    return n;
}
