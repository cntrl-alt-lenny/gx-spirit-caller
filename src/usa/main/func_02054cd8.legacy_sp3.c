/* func_02054cd8: twin of func_02054c84 with func_0206eda4 as
 * source. sp3.
 */

extern int func_0206eda4(int, int, int, int);
extern int Gs_CheckSocketResult(int x, int y);

int func_02054cd8(int arg0, int arg1, int arg2, int arg3) {
    return Gs_CheckSocketResult(func_0206eda4(arg0, arg1, arg2, arg3), -1);
}
