/* func_ov002_0229cc0c: thunk — `Link_Send(5, a, b, d)`. Same shape
 * as the anchor GsMem_Free (`func_0204543c(5, a, 0, d)`) but
 * passes the original arg1 as `b` rather than zero, and targets a
 * different function.
 */

extern int Link_Send(int a, int b, int c);

int func_ov002_0229cc0c(int a, int b) {
    return Link_Send(5, a, b);
}
