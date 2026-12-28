typedef struct {
    unsigned char unk00[0x20];
    int result; /* 0x20: what RTC_GetDate and RTC_GetTime return */
} RtcWork;

extern RtcWork gRtcState;

/* RtcCommonCallback calls it with the result of a request to the clock (0 is success) and the
 * request's argument. */
void RtcGetResultCallback(int result, int unused) {
    gRtcState.result = result;
}
