typedef struct {
    void (*fn)(void *arg);
    void *arg;
    unsigned char tag;
} Entry021a8220;

extern Entry021a8220 gSNDi_AlarmHandlers[];

void SNDi_CallAlarmHandler(int code) {
    Entry021a8220 *e = &gSNDi_AlarmHandlers[code & 0xff];

    if (((code >> 8) & 0xff) != e->tag) {
        return;
    }
    if (e->fn == 0) {
        return;
    }
    e->fn(e->arg);
}
