typedef struct {
    unsigned char pad[0x20];
    int result;
} Data_021a8438_bc20;

extern Data_021a8438_bc20 data_021a8358;
extern void RtcGetResultCallback(void *p);
extern void RtcWaitBusy(void);
extern int RTC_GetDateAsync(void *, void (*)(void *p), int);

int RTC_GetDate(void *a0) {
    int result = RTC_GetDateAsync(a0, RtcGetResultCallback, 0);

    data_021a8358.result = result;
    if (result == 0) {
        RtcWaitBusy();
    }
    return data_021a8358.result;
}
