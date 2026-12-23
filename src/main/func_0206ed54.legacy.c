/* func_0206ed54: StyleA -> 6-arg helper(a0,a1,a2,0,0,a3). */
typedef struct Socket Socket;
extern int func_0206d96c(Socket *s, char *buf, int len, unsigned short port, int addr, int flags);
int func_0206ed54(int sock, const void *buf, int len, int flags) {
    return func_0206d96c((Socket *)sock, (char *)buf, len, 0, 0, flags);
}
