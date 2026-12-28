/* SNDi_SetAlarmHandler: stride-12 table store — TABLE[a0] = {a1, a2}; bump+return the
 * f8 byte. (Count field is UNSIGNED char -> ldrb.) Legacy 1.2/sp2p3. */
typedef struct {
    void (*fn)(void *arg);
    void *arg;
    unsigned char tag;
} Entry021a8220;

extern Entry021a8220 gSNDi_AlarmHandlers[];

int SNDi_SetAlarmHandler(int slot, void (*handler)(void *), void *a2) {
    Entry021a8220 *e = &gSNDi_AlarmHandlers[slot];
    e->fn = handler;
    e->arg = a2;
    e->tag++;
    return e->tag;
}
