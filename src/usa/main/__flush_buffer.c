#include "../game/standard_file.h"
extern void __convert_from_newlines(char *buffer, int *length);
extern void __prep_buffer(volatile StandardFile *p);

int __flush_buffer(StandardFile *p, unsigned int *out) {
    int n = p->position - p->buffer;

    if (n != 0) {
        int result;

        p->count = n;
        if (p->binary == 0) {
            __convert_from_newlines(p->buffer, &p->count);
        }
        result = p->writeBuffer(p->handle, p->buffer, &p->writeCount, p->unk48);
        if (out != 0) {
            *out = p->count;
        }
        if (result != 0) {
            return result;
        }
        p->offset += p->count;
    }
    __prep_buffer(p);
    return 0;
}
