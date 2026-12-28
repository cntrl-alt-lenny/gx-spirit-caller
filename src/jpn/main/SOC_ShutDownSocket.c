/* SOC_ShutDownSocket: minimal pass-through thunk to SOCL_Shutdown. */

struct Socket;
extern int SOCL_Shutdown(struct Socket *socket);

int SOC_ShutDownSocket(void *p) {
    return SOCL_Shutdown(p);
}
