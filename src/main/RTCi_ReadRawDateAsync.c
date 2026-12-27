extern int RtcSendPxiCommand(int command);

int RTCi_ReadRawDateAsync(void) {
    return RtcSendPxiCommand(0x11);
}
