/* CPSi_sha1_calc: feed len bytes to a 64-byte block hash (SHA-style update):
 * bump the bit count, top up the pending block, run whole blocks, keep the rest. */
typedef struct {
    unsigned char _pad_00[0x14];
    unsigned int count_hi;
    unsigned int count_lo;
    unsigned char buf[64];
} Ctx;

extern void func_02094688(void *src, void *dst, int n);
extern void CPSi_sha1_block(Ctx *state, void *block);

void CPSi_sha1_calc(Ctx *context, unsigned char *data, unsigned int len) {
    unsigned int old;
    unsigned int part;
    unsigned int index;
    unsigned int i;

    old = context->count_lo;
    context->count_lo = old + (len << 3);
    index = (old >> 3) & 0x3f;
    if (context->count_lo < (len << 3)) {
        context->count_hi++;
    }
    part = 64 - index;
    context->count_hi += len >> 29;
    if (len >= part) {
        func_02094688(data, context->buf + index, part);
        index = 0;
        CPSi_sha1_block(context, context->buf);
        for (i = part; i + 63 < len; i += 64) {
            CPSi_sha1_block(context, data + i);
        }
    } else {
        i = 0;
    }
    func_02094688(data + i, context->buf + index, len - i);
}
