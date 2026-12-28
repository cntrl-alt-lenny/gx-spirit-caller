/* The volatile access keeps the store and subsequent read separate. */
#include "../game/standard_file.h"

void __prep_buffer(volatile StandardFile *p) {
    int t;

    p->position = p->buffer;
    t = p->bufferSize;
    p->count = t;
    p->count = t - (p->offset & p->alignmentMask);
    p->bufferOffset = p->offset;
}
