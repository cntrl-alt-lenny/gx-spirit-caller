/* RTCi_ReadRawDateAsync: thunk — `RtcSendPxiCommand` with r0 = mov #0x11. */

extern int RtcSendPxiCommand(int a, int b, int c, int d);

int RTCi_ReadRawDateAsync(int _unused, int b, int c, int d) {
    return RtcSendPxiCommand(0x11, b, c, d);
}
