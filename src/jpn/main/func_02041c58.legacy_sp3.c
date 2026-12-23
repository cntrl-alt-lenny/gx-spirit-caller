extern char data_020fe710[];
extern char data_020fe72c[];
extern char data_020fe8c8[];
extern void func_020926d0(void *p);
extern void func_02092660(void *p);
extern int func_020aace8(const char *s);
extern char *func_020aafd0(char *haystack, char *needle);
extern int func_020acd0c(const char *s);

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

int func_02041c58(Self *self) {
    Buffer *buf;
    char *text;
    char *body;
    char *p;
    char *value;
    char *end;
    char saved;

    text = self->buf.data;
    buf = &self->buf;
    if (func_020aafd0(text, data_020fe710) == 0) {
        return 0;
    }
    body = func_020aafd0(text, data_020fe710) + 4;
    func_020926d0(self->lock);
    self->bodyLength = buf->cur - body;
    func_02092660(self->lock);
    p = func_020aafd0(buf->data, data_020fe8c8);
    if (p == 0) {
        return 1;
    }
    value = p + func_020aace8(data_020fe8c8);
    end = func_020aafd0(value, data_020fe72c);
    saved = *end;
    *end = 0;
    func_020926d0(self->lock);
    self->length = func_020acd0c(value);
    func_02092660(self->lock);
    *end = saved;
    return 1;
}
