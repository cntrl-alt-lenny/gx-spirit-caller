extern int RtcSendPxiCommand(int command);

int RTCi_ReadRawTimeAsync(void) {
    return RtcSendPxiCommand(0x12);
}
