#include <runtime/string.h>

#include "../game/buddy_service.h"

int Gpi_CompactInputBuffer(GpConnection **connection, GpBuffer *buffer) {
    if (!buffer || !buffer->buffer || !buffer->pos) {
        return 0;
    }
    buffer->len -= buffer->pos;
    if (buffer->len != 0) {
        memmove(buffer->buffer, buffer->buffer + buffer->pos, buffer->len);
    }
    buffer->buffer[buffer->len] = 0;
    buffer->pos = 0;
    return 0;
}
