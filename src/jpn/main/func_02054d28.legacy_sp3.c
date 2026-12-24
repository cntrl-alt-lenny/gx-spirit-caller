/* func_02054d28: twin of func_02054c84 with func_0206ea10 as
 * source. sp3.
 */

extern int func_0206ea10(int);
extern int Gs_CheckSocketResult(int x, int y);

int func_02054d28(int arg0, int unused1) {
    return Gs_CheckSocketResult(func_0206ea10(arg0), -1);
}
