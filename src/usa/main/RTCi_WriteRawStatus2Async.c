extern int RtcSendPxiCommand(int command);

int RTCi_WriteRawStatus2Async(void) {
    return RtcSendPxiCommand(0x27);
}
