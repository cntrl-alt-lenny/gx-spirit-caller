/* SOCL_IsClosed: three-guard chain — negative param0, then SOCL_SocketIsInvalid,
 * then SOCL_SocketIsInTrash (this last guard succeeds by returning 1). */

extern int SOCL_SocketIsInvalid(int a0);
extern int SOCL_SocketIsInTrash(int socket);

int SOCL_IsClosed(int param0) {
    if (param0 < 0) {
        goto ret0;
    }
    if (SOCL_SocketIsInvalid(param0) == 0) {
        goto ret0;
    }
    if (SOCL_SocketIsInTrash(param0) == 0) {
        return 1;
    }
ret0:
    return 0;
}
