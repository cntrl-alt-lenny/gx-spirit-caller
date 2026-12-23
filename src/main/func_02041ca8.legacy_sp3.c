extern char data_020fe7f0[];
extern char data_020fe80c[];
extern char data_020fe9a8[];
extern void func_020927b8(void *p);
extern void func_02092748(void *p);
extern int func_020aaddc(const char *s);
extern char *func_020ab0c4(char *haystack, char *needle);
extern int func_020ace00(const char *s);

typedef struct {
    char *data;
    char *cur;
} Buffer;

typedef struct {
    char pad0[0x1a04];
    Buffer buf;
    char pad1a0c[8];
    char lock[0x18];
    int length;
    int bodyLength;
} Self;

int func_02041ca8(Self *self) {
    Buffer *buf;
    char *text;
    char *body;
    char *p;
    char *value;
    char *end;
    char saved;

    text = self->buf.data;
    buf = &self->buf;
    if (func_020ab0c4(text, data_020fe7f0) == 0) {
        return 0;
    }
    body = func_020ab0c4(text, data_020fe7f0) + 4;
    func_020927b8(self->lock);
    self->bodyLength = buf->cur - body;
    func_02092748(self->lock);
    p = func_020ab0c4(buf->data, data_020fe9a8);
    if (p == 0) {
        return 1;
    }
    value = p + func_020aaddc(data_020fe9a8);
    end = func_020ab0c4(value, data_020fe80c);
    saved = *end;
    *end = 0;
    func_020927b8(self->lock);
    self->length = func_020ace00(value);
    func_02092748(self->lock);
    *end = saved;
    return 1;
}
