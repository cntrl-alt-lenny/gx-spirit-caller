/* SOC_CloseSocket: minimal pass-through thunk to SOCL_Close. */

extern int SOCL_Close(void *self);

int SOC_CloseSocket(void *p) {
    return SOCL_Close(p);
}
