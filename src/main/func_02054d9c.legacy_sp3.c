/* func_02054d9c: twin of func_02054cf8 with func_0206ea84 as
 * source. sp3.
 */

extern int func_0206ea84(int);
extern int Gs_CheckSocketResult(int x, int y);

int func_02054d9c(int arg0, int unused1) {
    return Gs_CheckSocketResult(func_0206ea84(arg0), -1);
}
