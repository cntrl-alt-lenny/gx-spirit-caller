#include <runtime/string.h>
#include "../game/standard_file.h"

extern void __prep_buffer(volatile StandardFile *p);
extern int __flush_buffer(StandardFile *stream, unsigned int *out);
extern void *__memrchr(void *data, int value, int length);
extern unsigned int _u32_div_f(unsigned int a, unsigned int b);

unsigned int Runtime_WriteStream(char *dst, unsigned int size, unsigned int count, StandardFile *p) {
    int full;
    unsigned int n;
    unsigned int total;
    char *found;
    unsigned int chunk;

    if (Runtime_SetStreamOrientation(p, 0) == 0) {
        Runtime_SetStreamOrientation(p, -1);
    }
    n = size * count;
    if (n == 0 || p->error != 0 || p->kind == 0) {
        return 0;
    }
    full = (p->binary == 0 || p->buffering == 2 || p->buffering == 1);
    if (p->action == 0 && (p->access & 2)) {
        p->action = 1;
        __prep_buffer(p);
    }
    if (p->action != 1) {
        p->error = 1;
        p->available = 0;
        return 0;
    }
    total = 0;
    if (n != 0 && (p->position != p->buffer || full != 0)) {
        p->available = p->bufferSize - (p->position - p->buffer);
        do {
            chunk = p->available;
            found = 0;
            if (chunk > n) {
                chunk = n;
            }
            if (p->buffering == 1 && chunk != 0) {
                found = __memrchr(dst, 10, chunk);
                if (found != 0) {
                    chunk = found + 1 - dst;
                }
            }
            if (chunk != 0) {
                memcpy(p->position, dst, chunk);
                dst += chunk;
                n -= chunk;
                p->position += chunk;
                p->available -= chunk;
            }
            if (p->available == 0 || found != 0 || p->buffering == 0) {
                if (__flush_buffer(p, 0) != 0) {
                    p->error = 1;
                    n = 0;
                    p->available = 0;
                    break;
                }
            }
            total += chunk;
        } while (n != 0 && full != 0);
    }
    if (n != 0 && full == 0) {
        char *oldStart = p->buffer;
        unsigned int oldSize = p->bufferSize;
        p->buffer = dst;
        p->bufferSize = n;
        p->position = dst + n;
        if (__flush_buffer(p, &chunk) == 0) {
            total += chunk;
        } else {
            p->error = 1;
            p->available = 0;
        }
        p->buffer = oldStart;
        p->bufferSize = oldSize;
        __prep_buffer(p);
        p->available = 0;
    }
    if (p->buffering != 2) {
        p->available = 0;
    }
    return _u32_div_f(total, size);
}
