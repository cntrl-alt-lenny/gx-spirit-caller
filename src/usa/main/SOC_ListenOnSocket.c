/* SOC_ListenOnSocket: minimal pass-through thunk to SOCL_Listen. */

struct Socket;
extern int SOCL_Listen(struct Socket *socket);

int SOC_ListenOnSocket(void *p) {
    return SOCL_Listen(p);
}
