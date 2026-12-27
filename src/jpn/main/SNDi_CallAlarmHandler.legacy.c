typedef struct {
    void (*fn)(void *arg);
    void *arg;
    unsigned char tag;
} Entry021a8220;

extern Entry021a8220 data_021a8140[];

void SNDi_CallAlarmHandler(int code) {
    Entry021a8220 *e = &data_021a8140[code & 0xff];

    if (((code >> 8) & 0xff) != e->tag) {
        return;
    }
    if (e->fn == 0) {
        return;
    }
    e->fn(e->arg);
}
