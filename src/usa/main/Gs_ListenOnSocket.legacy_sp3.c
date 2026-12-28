/* Gs_ListenOnSocket: twin of Gs_SendBuffer with SOC_ListenOnSocket as
 * source. sp3.
 */

extern int SOC_ListenOnSocket(int);
extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_ListenOnSocket(int arg0, int unused1) {
    return Gs_CheckSocketResult(SOC_ListenOnSocket(arg0), -1);
}
