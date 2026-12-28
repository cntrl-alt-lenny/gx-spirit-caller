/* Runtime_GetStringLength: signed-byte strlen — counts bytes until the
 * NUL terminator.
 *
 * `ldrsb` (signed byte load) is mwcc's emit when the source pointer
 * is `char *` with `-char signed` (the project default).
 */

int Runtime_GetStringLength(const char *s) {
    int n = -1;
    do {
        n++;
    } while (*s++);
    return n;
}
