/* GsServerList_AppendBytes: appends `size` bytes at *dst, then moves *dst and *total on by that. */
#include <runtime/string.h>

void GsServerList_AppendBytes(char **dst, const void *src, int size, int *total) {
    memcpy(*dst, src, size);
    *total += size;
    *dst += size;
}
