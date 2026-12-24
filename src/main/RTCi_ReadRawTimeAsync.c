/* RTCi_ReadRawTimeAsync: thunk — `RtcSendPxiCommand` with r0 = mov #0x12. */

extern int RtcSendPxiCommand(int a);

int RTCi_ReadRawTimeAsync(void) {
    return RtcSendPxiCommand(0x12);
}
