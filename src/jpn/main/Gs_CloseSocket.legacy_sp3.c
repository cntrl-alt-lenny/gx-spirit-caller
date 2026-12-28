/* Gs_CloseSocket: twin of Gs_SendBuffer with SOC_CloseSocket as
 * source. sp3.
 */

extern int SOC_CloseSocket(int);
extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_CloseSocket(int socket) {
    return Gs_CheckSocketResult(SOC_CloseSocket(socket), -1);
}
