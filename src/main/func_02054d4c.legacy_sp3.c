/* func_02054d4c: twin of func_02054cf8 with func_0206ee18 as
 * source. sp3.
 */

extern int func_0206ee18(int, int, int, int);
extern int Gs_CheckSocketResult(int x, int y);

int func_02054d4c(int arg0, int arg1, int arg2, int arg3) {
    return Gs_CheckSocketResult(func_0206ee18(arg0, arg1, arg2, arg3), -1);
}
