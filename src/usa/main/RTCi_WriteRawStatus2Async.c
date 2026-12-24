/* RTCi_WriteRawStatus2Async: thunk — `RtcSendPxiCommand` with r0 = mov #0x27. */

extern int RtcSendPxiCommand(int a);

int RTCi_WriteRawStatus2Async(void) {
    return RtcSendPxiCommand(0x27);
}
