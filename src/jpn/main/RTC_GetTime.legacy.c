typedef struct {
    unsigned char pad[0x20];
    int result;
} Data_021a8438;

extern Data_021a8438 data_021a8358;
extern void RtcGetResultCallback(void *p);
extern void RtcWaitBusy(void);
extern int RTC_GetTimeAsync(void *time, void (*callback)(void *p), int);

int RTC_GetTime(void *time) {
    int result = RTC_GetTimeAsync(time, RtcGetResultCallback, 0);

    data_021a8358.result = result;
    if (result == 0) {
        RtcWaitBusy();
    }
    return data_021a8358.result;
}
