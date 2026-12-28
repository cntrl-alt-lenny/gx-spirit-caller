#include <runtime/string.h>
#include "../game/datagrams.h"

/* Appends a text with its final zero, cut to the room that is left. */
void GsReport_AppendString(GsReportBuffer *buffer, char *text) {
    int size = Runtime_GetStringLength(text) + 1;

    if (size > REPORT_BUFFER_SIZE - buffer->len) {
        size = REPORT_BUFFER_SIZE - buffer->len;
    }
    if (size == 0) {
        return;
    }
    memcpy(buffer->data + buffer->len, (signed char *)text, size);
    buffer->len += size;
    buffer->data[buffer->len - 1] = 0;
}
