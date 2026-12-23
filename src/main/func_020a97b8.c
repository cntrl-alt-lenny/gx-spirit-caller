/* func_020a97b8: the C library's qsort, a heap sort. The epilogue after the
 * endless loop (0x020a9914) is unreachable. */
void func_020a97b8(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *)) {
    unsigned int start;
    unsigned int child;
    signed char *node;
    signed char *next;
    signed char *parent;
    signed char *end;
    unsigned int offset;
    unsigned int minus;
    unsigned int n;
    signed char *a;
    signed char *b;
    signed char t;
    if (count < 2) return;
    start = (count >> 1) + 1;
    parent = (signed char *)base + size * (start - 1);
    end = (signed char *)base + size * (count - 1);
    offset = start * size;
    minus = size * -1;
    do {
        if (start > 1) {
            --start;
            offset -= size;
            parent -= size;
        } else {
            n = size;
            a = end;
            b = parent;
            while (n != 0) {
                t = *b;
                *b++ = *a;
                *a++ = t;
                --n;
            }
            if (--count == 1) return;
            end -= size;
        }
        child = start;
        next = (signed char *)base + (offset + minus);
        while (count >= child * 2) {
            child *= 2;
            node = next;
            next = (signed char *)base + size * (child - 1);
            if (count > child) {
                if (compare(next, next + size) < 0) {
                    ++child;
                    next += size;
                }
            }
            if (compare(node, next) >= 0) break;
            n = size;
            a = next;
            while (n != 0) {
                t = *node;
                *node++ = *a;
                *a++ = t;
                --n;
            }
        }
    } while (1);
}
