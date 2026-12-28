/* Mb_ReportWirelessError: pair-into-stack-then-dispatch (sp2p3 .legacy.c). */

typedef void (*fn_020a35dc_t)(int x, unsigned short *pair);

typedef struct {
    char            _pad[0x51c];
    fn_020a35dc_t   fn;          /* +0x51c */
} obj_020a35dc_t;

extern obj_020a35dc_t *gMbCommWork;

void Mb_ReportWirelessError(unsigned short a, int b) {
    unsigned short pair[2];
    if (b == 2) return;
    if (b == 0) return;
    pair[0] = a;
    pair[1] = b;
    gMbCommWork->fn(0xff, pair);
}
