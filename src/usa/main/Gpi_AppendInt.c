/* The call relies on the incoming third argument surviving until sprintf. */
#include <runtime/stdio.h>

extern unsigned char data_021000e8[];
extern int Gpi_AppendString(void *context, void *buffer, char *text);

int Gpi_AppendInt(void *context, void *dst, int unused2) {
    unsigned char buf[0x14];
    sprintf(buf, data_021000e8);
    return Gpi_AppendString(context, dst, buf);
}
