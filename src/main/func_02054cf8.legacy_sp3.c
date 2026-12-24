/* func_02054cf8: chain func_0206ed54() result into
 * Gs_CheckSocketResult(?, -1). sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    func_0206ed54
 *     mvn   r1, #0x0                     ; r1 = -1
 *     bl    Gs_CheckSocketResult
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

extern int func_0206ed54(int sock, const void *buf, int len, int flags);
extern int Gs_CheckSocketResult(int x, int y);

int func_02054cf8(int sock, const void *buf, int len, int flags) {
    return Gs_CheckSocketResult(func_0206ed54(sock, buf, len, flags), -1);
}
