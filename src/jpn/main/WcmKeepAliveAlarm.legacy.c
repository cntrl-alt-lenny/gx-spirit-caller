extern void WCMi_CpsifSendNullPacket(void);
extern void WCMi_ResetKeepAliveAlarm(void);

void WcmKeepAliveAlarm(int x) {
    WCMi_CpsifSendNullPacket();
    WCMi_ResetKeepAliveAlarm();
}
