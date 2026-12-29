#include "../game/format_text.h"
#include <runtime/string.h>

int __StringWrite(void *context, const char *src, int size) {
    PrintBuffer *p = context;
    int old = p->cursor;

    if ((unsigned int)(old + size) > p->limit) {
        size = p->limit - old;
    }
    memcpy(p->data + old, (signed char *)src, size);
    p->cursor += size;
    return 1;
}
