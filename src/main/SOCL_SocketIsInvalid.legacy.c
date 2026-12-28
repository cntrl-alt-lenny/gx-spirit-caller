/* SOCL_SocketIsInvalid: twin of SOCL_SocketIsInTrash — table symbol gSoclSocketList,
 * inverted result polarity (0 on hit vs. 1 on hit-or-skip). */

extern int SOCLi_SocketGetNextPtr(int self, int target);
extern char gSoclSocketList[];

int SOCL_SocketIsInvalid(int param0) {
    if (param0 <= 0) {
        goto ret1;
    }
    if (SOCLi_SocketGetNextPtr((int)gSoclSocketList, param0) != 0) {
        goto ret0;
    }
ret1:
    return 1;
ret0:
    return 0;
}
