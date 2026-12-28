extern unsigned short *wmemcpy(unsigned short *a, const unsigned short *b, int c);

#include "game/wide_print_buffer.h"

unsigned short *__wStringWrite(WidePrintBuffer *buf, const unsigned short *src, unsigned int count) {
    unsigned short *result;

    if (buf->pos + count > buf->size) {
        count = buf->size - buf->pos;
    }
    result = wmemcpy(buf->data + buf->pos, src, count);
    buf->pos += count;
    return result;
}
