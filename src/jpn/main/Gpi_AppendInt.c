#include <runtime/stdio.h>
#include "../game/buddy_service.h"

extern char gGpiAppendIntFormat[];    /* %d */

/* Gpi_AppendString for a number. */
int Gpi_AppendInt(GpConnection **connection, GpBuffer *buffer, int value) {
    char text[0x14];

    sprintf(text, gGpiAppendIntFormat, value);
    return Gpi_AppendString(connection, buffer, text);
}
