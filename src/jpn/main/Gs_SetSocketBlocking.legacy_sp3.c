struct Socket;
extern int SOC_Fcntl(struct Socket *socket, int action, int flags);

int Gs_SetSocketBlocking(struct Socket *self, int flag) {
    int cur = SOC_Fcntl(self, 3, 0);
    int newval = flag ? (cur & ~4) : (cur | 4);
    return SOC_Fcntl(self, 4, newval) == 0;
}
