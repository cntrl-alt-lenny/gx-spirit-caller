typedef struct TextSink {
    unsigned int room;
    char *cursor;
    char *start;
} TextSink;

void string_put_string(TextSink *p, const char *source, int count) {
    unsigned int i;
    unsigned int clamped;

    if (count <= 0) {
        return;
    }
    clamped = p->room;
    if (clamped > (unsigned int)count) {
        clamped = count;
    }
    for (i = 0; i < clamped; i++) {
        p->cursor[i] = source[i];
    }
    p->room -= clamped;
    p->cursor += count;
}
