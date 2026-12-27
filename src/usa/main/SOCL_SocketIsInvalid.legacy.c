/* SOCL_SocketIsInvalid: twin of SOCL_SocketIsInTrash — table symbol data_0219ec68,
 * inverted result polarity (0 on hit vs. 1 on hit-or-skip). */

extern int SOCLi_SocketGetNextPtr(int self, int target);
extern char data_0219ec68[];

int SOCL_SocketIsInvalid(int param0) {
    if (param0 <= 0) {
        goto ret1;
    }
    if (SOCLi_SocketGetNextPtr((int)data_0219ec68, param0) != 0) {
        goto ret0;
    }
ret1:
    return 1;
ret0:
    return 0;
}
