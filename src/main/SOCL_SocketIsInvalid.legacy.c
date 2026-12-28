/* SOCL_SocketIsInvalid: twin of SOCL_SocketIsInTrash — table symbol gSoclSocketList,
 * inverted result polarity (0 on hit vs. 1 on hit-or-skip). */

struct Socket;
extern struct Socket **SOCLi_SocketGetNextPtr(struct Socket **head, struct Socket *socket);
extern struct Socket *gSoclSocketList;

int SOCL_SocketIsInvalid(int param0) {
    if (param0 <= 0) {
        goto ret1;
    }
    if (SOCLi_SocketGetNextPtr(&gSoclSocketList, (struct Socket *)param0) != 0) {
        goto ret0;
    }
ret1:
    return 1;
ret0:
    return 0;
}
