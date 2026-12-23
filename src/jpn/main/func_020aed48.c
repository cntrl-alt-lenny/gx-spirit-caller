/* func_020aed48: halfword (wide-char) strlen — counts u16 elements
 * until the zero terminator.
 */

int func_020aed48(const unsigned short *s) {
    int n = -1;
    do {
        n++;
    } while (*s++);
    return n;
}
