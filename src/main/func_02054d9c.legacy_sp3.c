/* func_02054d9c: twin of func_02054cf8 with SOC_ListenOnSocket as
 * source. sp3.
 */

extern int SOC_ListenOnSocket(int);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054d9c(int arg0, int unused1) {
    return Gs_CheckSocketResult(SOC_ListenOnSocket(arg0), -1);
}
