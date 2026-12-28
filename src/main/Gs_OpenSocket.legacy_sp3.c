/* Gs_OpenSocket: 6th twin of the `Gs_SendBuffer` series.
 * sp3 signature.
 */

extern int SOC_OpenSocket(int family, int sel, int protocol);
extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_OpenSocket(int arg0, int arg1, int unused2) {
    return Gs_CheckSocketResult(SOC_OpenSocket(arg0, arg1, unused2), -1);
}
