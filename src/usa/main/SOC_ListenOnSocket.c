/* SOC_ListenOnSocket: minimal pass-through thunk to SOCL_Listen. */

extern int SOCL_Listen(void *socket);

int SOC_ListenOnSocket(void *p) {
    return SOCL_Listen(p);
}
