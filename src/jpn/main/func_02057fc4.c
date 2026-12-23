/* func_02057fc4: small wrapper. Format a 0x14 stack record via
 * func_020a9698, then call func_02057ffc(arg0, arg1, &record).
 *   stmdb {r4,r5,lr}; sub sp,#0x14; mov r4,r1; mov r5,r0
 *   ldr r1,=data_021000e8; add r0,sp,#0; bl func_020a9698
 *   add r2,sp,#0; mov r0,r5; mov r1,r4; bl func_02057ffc
 */

extern unsigned char data_021000e8[];
extern void func_020a9698(void *dst, const void *src);
extern int func_02057ffc(void *ctx, void *buf, char *s);

void func_02057fc4(void *a0, void *a1, int unused2) {
    unsigned char buf[0x14];
    func_020a9698(buf, data_021000e8);
    func_02057ffc(a0, a1, buf);
}
