/* SOC_ShutDownSocket: minimal pass-through thunk to SOCL_Shutdown. */

struct Socket;
extern int SOCL_Shutdown(struct Socket *socket);

int SOC_ShutDownSocket(int socket) {
    return SOCL_Shutdown((struct Socket *)socket);
}
