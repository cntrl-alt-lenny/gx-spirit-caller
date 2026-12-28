extern int SOC_ListenOnSocket(int socket);
extern int Gs_CheckSocketResult(int result, int fallback);

/* The caller supplies a backlog, but the socket function only takes the socket. */
int Gs_ListenOnSocket(int sock, int backlog) {
    return Gs_CheckSocketResult(SOC_ListenOnSocket(sock), -1);
}
