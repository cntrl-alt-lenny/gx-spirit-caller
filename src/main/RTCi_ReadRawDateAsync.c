/* RTCi_ReadRawDateAsync: thunk — `RtcSendPxiCommand` with r0 = mov #0x11. */

extern int RtcSendPxiCommand(int a);

int RTCi_ReadRawDateAsync(void) {
    return RtcSendPxiCommand(0x11);
}
