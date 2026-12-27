/* func_02054c84: chain SOC_SendBuffer() result into
 * Gs_CheckSocketResult(?, -1). sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    SOC_SendBuffer
 *     mvn   r1, #0x0                     ; r1 = -1
 *     bl    Gs_CheckSocketResult
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

extern int SOC_SendBuffer(int sock, const void *buf, int len, int flags);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054c84(int sock, const void *buf, int len, int flags) {
    return Gs_CheckSocketResult(SOC_SendBuffer(sock, buf, len, flags), -1);
}
