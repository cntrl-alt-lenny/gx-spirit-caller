#include "../game/buddy_service.h"

/* Gpi_AppendBytes for a text, without its final zero. */
int Gpi_AppendString(GpConnection **connection, GpBuffer *buffer, char *text) {
    int length = Runtime_GetStringLength(text);

    return Gpi_AppendBytes(connection, buffer, text, length);
}
