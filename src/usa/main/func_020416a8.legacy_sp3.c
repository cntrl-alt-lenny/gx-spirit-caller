extern char data_020fe818[];
extern char data_020fe710[];
extern int func_020aace8(const char *s);
extern unsigned char *func_020aafd0(unsigned char *haystack, const unsigned char *needle);
extern signed char *func_020a7294(signed char *dst, signed char *src, int n);
extern int OS_SNPrintf(signed char *buffer, int bufsz, const signed char *format, ...);
typedef struct {
    char *data;
    char *cur;
    char *end;
    int size;
} Buffer;
extern int func_02041360(char *self, Buffer *buf, int extra);
int func_020416a8(char *self, const char *s, const char *value) {
    int len;
    Buffer *buf;
    int formatlen;
    int room;
    char saved;
    char *p;
    int n;
    buf = (Buffer *)(self + 0x19f4);
    len = func_020aace8(value);
    formatlen = func_020aace8(data_020fe818);
    len += formatlen - 4 + func_020aace8(s);
    room = buf->end - buf->cur;
    if (len + 1 > room) {
        if (func_02041360(self, buf, len - room + 1) == 0) {
            return 1;
        }
    }
    p = (char *)func_020aafd0((unsigned char *)buf->data, (const unsigned char *)data_020fe710) + 2;
    saved = *p;
    func_020a7294((signed char *)(p + len), (signed char *)p, func_020aace8(p) + 1);
    n = OS_SNPrintf((signed char *)p, len + 1, (const signed char *)data_020fe818, s, value);
    p[n] = saved;
    buf->cur += len;
    return 0;
}

