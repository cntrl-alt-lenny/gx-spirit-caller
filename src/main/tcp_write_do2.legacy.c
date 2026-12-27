/* tcp_write_do2: guard on tcp_write_do(a,b,e,f); if zero, return it. If
 * d==0, also return that same first result (not a fresh 0 -- the original
 * never re-materializes r0 on this path). Otherwise tail through a second
 * tcp_write_do(c,d,e,0) call. */

extern int tcp_write_do(int data, int remaining, int ctx, int single);

int tcp_write_do2(int a, int b, int c, int d, int e, int f) {
    int result = tcp_write_do(a, b, e, f);
    if (result == 0) {
        return result;
    }
    if (d == 0) {
        return result;
    }
    return tcp_write_do(c, d, e, 0);
}
