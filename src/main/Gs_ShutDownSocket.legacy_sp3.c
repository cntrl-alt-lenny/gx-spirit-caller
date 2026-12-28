extern int SOC_ShutDownSocket(int socket);
extern int Gs_CheckSocketResult(int result, int fallback);

/* Shuts the socket down; returns -1 for an error. The second argument is not used. */
int Gs_ShutDownSocket(int socket, int unused) {
    return Gs_CheckSocketResult(SOC_ShutDownSocket(socket), -1);
}
