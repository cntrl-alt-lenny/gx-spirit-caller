/* RTCi_ReadRawTimeAsync: thunk — `RtcSendPxiCommand` with r0 = mov #0x12. */

extern int RtcSendPxiCommand(int a, int b, int c, int d);

int RTCi_ReadRawTimeAsync(int _unused, int b, int c, int d) {
    return RtcSendPxiCommand(0x12, b, c, d);
}
