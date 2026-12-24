/* Gpi_AppendInt: small wrapper. Format a 0x14 stack record via
 * sprintf, then call Gpi_AppendString(arg0, arg1, &record).
 *   stmdb {r4,r5,lr}; sub sp,#0x14; mov r4,r1; mov r5,r0
 *   ldr r1,=data_021000e8; add r0,sp,#0; bl sprintf
 *   add r2,sp,#0; mov r0,r5; mov r1,r4; bl Gpi_AppendString
 */

#include <runtime/stdio.h>

extern unsigned char data_021000e8[];
extern int Gpi_AppendString(void *ctx, void *buf, char *s);

int Gpi_AppendInt(void *a0, void *a1, int unused2) {
    unsigned char buf[0x14];
    sprintf(buf, data_021000e8);
    return Gpi_AppendString(a0, a1, buf);
}
