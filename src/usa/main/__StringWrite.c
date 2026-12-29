#include "../game/format_text.h"
#include <runtime/string.h>

typedef struct {
    unsigned char *data;
    unsigned int limit;
    int cursor;
} Buffer;

int __StringWrite(void *context, const char *src, int size) {
    Buffer *p = context;
    int old = p->cursor;

    if ((unsigned int)(old + size) > p->limit) {
        size = p->limit - old;
    }
    memcpy(p->data + old, (signed char *)src, size);
    p->cursor += size;
    return 1;
}
