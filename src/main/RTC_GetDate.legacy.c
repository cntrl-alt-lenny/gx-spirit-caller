typedef struct {
    unsigned char pad[0x20];
    int result;
} Data_021a8438_bc20;

extern Data_021a8438_bc20 data_021a8438;
extern void RtcGetResultCallback(void *p);
extern void RtcWaitBusy(void);
extern int RTC_GetDateAsync(void *date, void (*callback)(void *p), int);

int RTC_GetDate(void *date) {
    int result = RTC_GetDateAsync(date, RtcGetResultCallback, 0);

    data_021a8438.result = result;
    if (result == 0) {
        RtcWaitBusy();
    }
    return data_021a8438.result;
}
