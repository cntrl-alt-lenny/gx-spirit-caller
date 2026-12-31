#include "../game/peer_text.h"
#include <runtime/stdio.h>
#include <runtime/string_compare.h>
#include <runtime/string_size.h>

#include "../game/buddy_service.h"

int Gpi_ReadPeerFrame(GpConnection **connection, GpBuffer *buffer, char **out, int *type,
                      int *length) {
    char tmp[16];
    char *end;
    int n;
    *out = 0;
    if (buffer->len < 5) {
        return 0;
    }
    end = Strchr(buffer->buffer, 10);
    if (end) {
        if (strncmp((unsigned char *)(end - 5), (unsigned char *)gGpiPeerHeaderEndKey, 5) != 0) {
            return 3;
        }
        *end = 0;
        if (Gpi_CopyCommandValue(buffer->buffer, gGpiPeerMessageTypeKey, tmp, 16) == 0) {
            return 3;
        }
        *type = atol(tmp);
        if (Gpi_CopyCommandValue(buffer->buffer, gGpiPeerReadLengthKey, tmp, 16) == 0) {
            return 3;
        }
        n = atol(tmp);
        if (buffer->len > n + 1 + (end - buffer->buffer)) {
            if (end[n + 1] != 0) {
                return 3;
            }
            *out = end + 1;
            *length = n;
            buffer->pos = n + 1 + (end - buffer->buffer) + 1;
        } else {
            *end = 10;
        }
    }
    return 0;
}
