struct Socket;
struct SocketAddress;
extern int SOC_Accept(struct Socket *socket, struct SocketAddress *from);
extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_AcceptSocket(int a, unsigned char *b, int *c) {
    int r;
    *b = (unsigned char)*c;
    /* A socket number is the address of its object. */
    r = SOC_Accept((struct Socket *)a, (struct SocketAddress *)b);
    *c = *b;
    return Gs_CheckSocketResult(r, -1);
}
