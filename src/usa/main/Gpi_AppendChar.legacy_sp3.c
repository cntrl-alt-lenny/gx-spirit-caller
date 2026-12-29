#include "../game/profile_buffer_text.h"
#include "game/profile_buffer.h"

extern void *GsMem_ResizeBlock(void *p, int size);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

int Gpi_AppendChar(void *ctx, GpBuffer *b, char c) {
    int len;
    int cap;
    char *data;

    if (b == 0) {
        Assert_Fail(gGpiOutputBufferAssertText, gGpiBufferFileName, 0, 0x25);
    }
    len = b->len;
    cap = b->capacity;
    data = b->buffer;
    if (cap == len) {
        cap += 0x800;
        data = GsMem_ResizeBlock(data, cap + 1);
        if (data == 0) {
            Gpi_SetErrorString(ctx, gGpiBufferOutOfMemoryText);
            return 1;
        }
    }
    data[len] = c;
    data[len + 1] = 0;
    b->len++;
    b->capacity = cap;
    b->buffer = data;
    return 0;
}
