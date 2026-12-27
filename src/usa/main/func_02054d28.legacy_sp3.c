/* func_02054d28: twin of func_02054c84 with SOC_ListenOnSocket as
 * source. sp3.
 */

extern int SOC_ListenOnSocket(int);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054d28(int arg0, int unused1) {
    return Gs_CheckSocketResult(SOC_ListenOnSocket(arg0), -1);
}
