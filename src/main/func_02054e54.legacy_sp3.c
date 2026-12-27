/* func_02054e54: twin of func_02054cf8 with func_0206ecc0 as
 * source. sp3.
 */

extern int func_0206ecc0(int);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054e54(int arg0, int unused1) {
    return Gs_CheckSocketResult(func_0206ecc0(arg0), -1);
}
