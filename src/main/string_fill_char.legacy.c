typedef struct TextSink {
    unsigned int room;
    char *cursor;
    char *start;
} TextSink;

void string_fill_char(TextSink *p, char val, int count) {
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
        p->cursor[i] = val;
    }
    p->room -= clamped;
    p->cursor += count;
}
