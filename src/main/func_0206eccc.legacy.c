typedef struct {
    unsigned char  len;
    unsigned char  family;
    unsigned short port;
    unsigned int   addr;
} SockAddr_0206eccc_t;

extern int func_0206d96c(void *a, int b, int c, int port, unsigned int addr, int flags);

static inline unsigned short Swap16_0206eccc(unsigned short v) {
    return ((v >> 8) & 0xff) | ((v << 8) & 0xff00);
}

static inline unsigned int Swap32_0206eccc(unsigned int v) {
    return ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
}

int func_0206eccc(void *a, int b, int c, int flags, SockAddr_0206eccc_t *to) {
    int port;
    unsigned int addr;

    if (to) {
        port = Swap16_0206eccc(to->port);
        addr = Swap32_0206eccc(to->addr);
    } else {
        port = 0;
        addr = 0;
    }
    return func_0206d96c(a, b, c, port, addr, flags);
}
