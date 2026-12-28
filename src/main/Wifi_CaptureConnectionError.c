/* Wifi_CaptureConnectionError: P-9 early-return — kind-filter + helper call.
 *
 *     push  {r4, lr}
 *     mov   r4, r0
 *     bl    Dwc_UpdateConnectionStatus
 *     cmp   r0, #0x4
 *     beq   .L_02033388
 *     cmp   r0, #0x7
 *     cmpne r0, #0x8
 *     bne   .L_02033388
 *     mov   r0, r4
 *     bl    Wifi_CaptureError
 *     cmp   r0, #0x0
 *     mvnne r0, #0x0
 *     popne {r4, pc}
 * .L_02033388:
 *     mov   r0, #0x0
 *     pop   {r4, pc}
 */

extern int Dwc_UpdateConnectionStatus(void);
struct WifiSession;
extern int Wifi_CaptureError(struct WifiSession *session);

int Wifi_CaptureConnectionError(struct WifiSession *p) {
    int kind = Dwc_UpdateConnectionStatus();
    if (kind == 4) goto end;
    if (kind != 7 && kind != 8) goto end;
    if (Wifi_CaptureError(p) != 0) return -1;
end:
    return 0;
}
