/* func_02011b34: u16-table lookup + tail-call. Sibling of func_02011b18
 * with a different callee target (func_020119e0 vs func_020119a8).
 */

extern char *func_020119e0(int i);
extern unsigned short data_020b4938[];

char *func_02011b34(int i) {
    return func_020119e0(data_020b4938[i]);
}
