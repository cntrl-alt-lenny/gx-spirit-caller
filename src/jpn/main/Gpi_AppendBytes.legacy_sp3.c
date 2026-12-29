#include "../game/profile_text.h"
#include "../game/profile_buffer_text.h"
#include <runtime/string.h>
#include "../game/buddy_service.h"

#define GROWTH 0x800

/* Adds the bytes and a final zero, growing the buffer if needed. */
int Gpi_AppendBytes(GpConnection **connection, GpBuffer *buffer, const char *data, int size) {
    int len;
    int capacity;
    char *bytes;

    if (data == 0) {
        Assert_Fail(gGpiStringAssertText, gGpiBufferFileName, 0, 0x51);
    }
    if (size < 0) {
        Assert_Fail(gGpiStringLenAssertText, gGpiBufferFileName, 0, 0x52);
    }
    if (buffer == 0) {
        Assert_Fail(gGpiOutputBufferAssertText, gGpiBufferFileName, 0, 0x53);
    }
    if (data == 0) {
        return GP_NO_ERROR;
    }
    len = buffer->len;
    capacity = buffer->capacity;
    bytes = buffer->buffer;
    if (capacity - len < size) {
        capacity += size < GROWTH ? GROWTH : size;
        bytes = GsMem_ResizeBlock(bytes, capacity + 1);
        if (bytes == 0) {
            Gpi_SetErrorString(connection, gGpiBufferOutOfMemoryText);
            return GP_OUT_OF_MEMORY;
        }
    }
    memcpy(bytes + len, data, size);
    bytes[len + size] = 0;
    buffer->len += size;
    buffer->capacity = capacity;
    buffer->buffer = bytes;
    return GP_NO_ERROR;
}
