/* RTCi_WriteRawStatus2Async: thunk — `RtcSendPxiCommand` with r0 = mov #0x27. */

extern int RtcSendPxiCommand(int a, int b, int c, int d);

int RTCi_WriteRawStatus2Async(int _unused, int b, int c, int d) {
    return RtcSendPxiCommand(0x27, b, c, d);
}
