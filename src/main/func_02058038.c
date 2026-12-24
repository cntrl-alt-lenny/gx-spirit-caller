/* func_02058038: small wrapper. Format a 0x14 stack record via
 * sprintf, then call func_02058070(arg0, arg1, &record).
 *   stmdb {r4,r5,lr}; sub sp,#0x14; mov r4,r1; mov r5,r0
 *   ldr r1,=data_021001c8; add r0,sp,#0; bl sprintf
 *   add r2,sp,#0; mov r0,r5; mov r1,r4; bl func_02058070
 */

#include <runtime/stdio.h>

extern unsigned char data_021001c8[];
extern int func_02058070(void *ctx, void *buf, char *s);

int func_02058038(void *a0, void *a1, int unused2) {
    unsigned char buf[0x14];
    sprintf(buf, data_021001c8);
    return func_02058070(a0, a1, buf);
}
