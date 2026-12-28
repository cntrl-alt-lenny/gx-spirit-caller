#include "../game/buddy_service.h"

/* Gpi_AppendBytes for a text, without its final zero. */
int Gpi_AppendString(GpConnection **connection, GpBuffer *buffer, char *text) {
    int length = func_020aace8(text);

    return Gpi_AppendBytes(connection, buffer, text, length);
}
