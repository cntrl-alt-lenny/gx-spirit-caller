/* func_02054de0: twin of func_02054c84 with func_0206ec4c as
 * source. sp3.
 */

extern int func_0206ec4c(int);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054de0(int arg0, int unused1) {
    return Gs_CheckSocketResult(func_0206ec4c(arg0), -1);
}
