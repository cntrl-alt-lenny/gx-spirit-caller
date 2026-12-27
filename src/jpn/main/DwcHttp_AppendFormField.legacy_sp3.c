extern char data_020fe80c[];
extern char data_020fe810[];
extern int func_020aace8(const char *s);
extern int OS_SNPrintf(signed char *buffer, int bufsz, const signed char *format, ...);
extern int func_02043868(const void *src, unsigned int len, char *dst, unsigned int capacity);
typedef struct {
    char *data;
    char *cur;
    char *end;
    int size;
} Buffer;
extern int func_02041360(char *self, Buffer *buf, int extra);
int DwcHttp_AppendFormField(char *self, const char *s, const void *src, unsigned int size) {
    int len;
    Buffer *buf;
    const char *format;
    int needed;
    int room;
    int n;
    buf = (Buffer *)(self + 0x19f4);
    format = *(int *)(self + 0x19f0) == 0 ? data_020fe80c : data_020fe810;
    ++*(int *)(self + 0x19f0);
    len = func_02043868(src, size, 0, 0);
    needed = func_020aace8(format) - 2 + func_020aace8(s) + len;
    room = buf->end - buf->cur;
    if (needed > room) {
        if (func_02041360(self, buf, needed - room + 1) == 0) {
            return 1;
        }
        room = buf->end - buf->cur;
    }
    n = OS_SNPrintf((signed char *)buf->cur, room, (const signed char *)format, s);
    buf->cur += n;
    if (func_02043868(src, size, buf->cur, buf->end - buf->cur - 1) < 0) {
        return 1;
    }
    buf->cur += len;
    *buf->cur = 0;
    return 0;
}
