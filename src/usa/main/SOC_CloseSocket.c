/* SOC_CloseSocket: minimal pass-through thunk to SOCL_Close. */

struct Socket;
extern int SOCL_Close(struct Socket *socket);

int SOC_CloseSocket(int socket) {
    return SOCL_Close((struct Socket *)socket);
}
