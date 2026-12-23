/* func_0201d660: lookup-or-zero. Calls func_0201d5cc(x, 'BGDT')
 * and returns r->byte_a if non-null, else 0. Predicated
 * `ldrneb` + `moveq`.
 */

extern unsigned char *func_0201d5cc(int x, int sig);

int func_0201d660(int x) {
    unsigned char *r = func_0201d5cc(x, 0x42474454);
    if (r != 0) return r[0xa];
    return 0;
}
