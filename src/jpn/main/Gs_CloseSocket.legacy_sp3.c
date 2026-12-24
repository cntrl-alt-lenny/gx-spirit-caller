/* Gs_CloseSocket: twin of func_02054c84 with func_0206ec40 as
 * source. sp3.
 */

extern int func_0206ec40(int);
extern int Gs_CheckSocketResult(int x, int y);

int Gs_CloseSocket(int arg0) {
    return Gs_CheckSocketResult(func_0206ec40(arg0), -1);
}
