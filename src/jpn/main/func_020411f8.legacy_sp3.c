extern int func_020aace8(const char *s);
extern char *func_020aadcc(char *dst, const char *src, unsigned int n);
extern unsigned char *func_020aafd0(unsigned char *haystack, const unsigned char *needle);
extern int func_020acd0c(const char *s);
extern unsigned char data_020fe7b4[], data_020fe7bc[], data_020fe7c8[], data_020fe7cc[];
typedef struct {
    char pad[0x1024];
    char text[0x100];
    unsigned char *host;
    unsigned char *path;
    int mode;
    unsigned short port;
} Context;
int func_020411f8(Context *self, const char *text) {
    unsigned char *port = 0;
    unsigned char *p;
    int length;
    if ((unsigned int)func_020aace8(text) >= 0x100) return 0;
    func_020aadcc(self->text, text, 0x100);
    length = func_020aace8(text);
    if (length != func_020aace8(self->text)) return 0;
    p = func_020aafd0((unsigned char *)self->text, data_020fe7b4);
    if (p) {
        self->host = (unsigned char *)self + 0x102b;
        self->mode = 0;
        self->port = 0x50;
    } else {
        p = func_020aafd0((unsigned char *)self->text, data_020fe7bc);
        if (!p) return 0;
        self->host = p + 8;
        self->mode = 1;
        self->port = 0x1bb;
    }
    p = func_020aafd0(self->host, data_020fe7c8);
    if (p) {
        *p = 0;
        port = p + 1;
    }
    p = func_020aafd0(self->host, data_020fe7cc);
    if (!p) {
        self->path = 0;
    } else {
        *p = 0;
        self->path = p + 1;
    }
    if (port) self->port = func_020acd0c((char *)port);
    return 1;
}

