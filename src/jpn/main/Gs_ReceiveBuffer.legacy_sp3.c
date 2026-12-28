struct Socket;

extern int SOC_ReceiveBuffer(struct Socket *socket, int buffer, int size, int flags);
extern int Gs_CheckSocketResult(int result, int fallback);

/* Returns the number of bytes received, or -1 for an error. */
int Gs_ReceiveBuffer(int sock, void *buffer, int size, int flags) {
    return Gs_CheckSocketResult(SOC_ReceiveBuffer((struct Socket *)sock, (int)buffer, size, flags),
                                -1);
}
