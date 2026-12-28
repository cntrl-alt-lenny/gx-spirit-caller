extern void WCMi_CpsifSendNullPacket(void);
extern void WCMi_ResetKeepAliveAlarm(void);

void WcmKeepAliveAlarm(void *unused) {
    WCMi_CpsifSendNullPacket();
    WCMi_ResetKeepAliveAlarm();
}
