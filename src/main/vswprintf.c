#include "game/wide_print_buffer.h"

extern unsigned short *__wStringWrite(WidePrintBuffer *buf, const unsigned short *src, unsigned int count);
extern int __wpformatter(unsigned short *(*write)(WidePrintBuffer *, const unsigned short *, unsigned int),
    WidePrintBuffer *ctx, const unsigned short *fmt, int *args);

int vswprintf(unsigned short *data, unsigned int size, const unsigned short *format, void *args) {
    WidePrintBuffer buf;
    int result;

    buf.data = data;
    buf.size = size;
    buf.pos = 0;
    result = __wpformatter(__wStringWrite, &buf, format, args);
    if (result < 0) {
        return result;
    }
    if ((unsigned int)result < size) {
        data[result] = 0;
        return result;
    }
    (data + size)[-1] = 0;
    return -1;
}
