typedef struct {
    unsigned char pad[0x20];
    int result;
} Data_021a8438_bc20;

extern Data_021a8438_bc20 gRtcState;
extern void RtcGetResultCallback(int result, int unused);
extern void RtcWaitBusy(void);
extern int RTC_GetDateAsync(void *date, void (*callback)(int result, int arg), int arg);

int RTC_GetDate(void *date) {
    int result = RTC_GetDateAsync(date, RtcGetResultCallback, 0);

    gRtcState.result = result;
    if (result == 0) {
        RtcWaitBusy();
    }
    return gRtcState.result;
}
