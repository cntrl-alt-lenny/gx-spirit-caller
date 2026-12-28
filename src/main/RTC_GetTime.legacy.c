typedef struct {
    unsigned char pad[0x20];
    int result;
} Data_021a8438;

extern Data_021a8438 gRtcState;
extern void RtcGetResultCallback(int result, int unused);
extern void RtcWaitBusy(void);
extern int RTC_GetTimeAsync(void *time, void (*callback)(int result, int arg), int arg);

int RTC_GetTime(void *time) {
    int result = RTC_GetTimeAsync(time, RtcGetResultCallback, 0);

    gRtcState.result = result;
    if (result == 0) {
        RtcWaitBusy();
    }
    return gRtcState.result;
}
