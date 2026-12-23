/* wcslen: halfword (wide-char) strlen — counts u16 elements
 * until the zero terminator.
 */

int wcslen(const unsigned short *s) {
    int n = -1;
    do {
        n++;
    } while (*s++);
    return n;
}
