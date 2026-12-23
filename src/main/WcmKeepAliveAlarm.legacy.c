/* WcmKeepAliveAlarm: 2-call helper, no arg passing. Style A.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    WCMi_CpsifSendNullPacket
 *     bl    WCMi_ResetKeepAliveAlarm
 *     add   sp, sp, #0x4
 *     ldmia sp!, {lr}
 *     bx    lr
 */

extern void WCMi_CpsifSendNullPacket(int x);
extern void WCMi_ResetKeepAliveAlarm(void);

void WcmKeepAliveAlarm(int x) {
    WCMi_CpsifSendNullPacket(x);
    WCMi_ResetKeepAliveAlarm();
}
