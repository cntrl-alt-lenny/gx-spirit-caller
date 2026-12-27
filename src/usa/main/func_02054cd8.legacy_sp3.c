/* func_02054cd8: twin of func_02054c84 with SOC_ReceiveBuffer as
 * source. sp3.
 */

extern int SOC_ReceiveBuffer(int, int, int, int);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054cd8(int arg0, int arg1, int arg2, int arg3) {
    return Gs_CheckSocketResult(SOC_ReceiveBuffer(arg0, arg1, arg2, arg3), -1);
}
