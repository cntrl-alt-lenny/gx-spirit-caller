/* Only one request can be pending at a time: returns 1 then. Else returns 3 when the request cannot
 * be sent, 0 when it was. */

#include <nitro/os_irq.h>

typedef struct {
    int f_0;
    int f_4;
    int f_8;
    char _pad_c[4];
    int f_10;
    int f_14;
    int f_18;
} data_t;

extern data_t gRtcState;
extern int RTCi_ReadRawTimeAsync(void);

int RTC_GetTimeAsync(void *time, void (*callback)(int result, int arg), int arg) {
    int saved = OS_DisableIrq();
    if (gRtcState.f_0 != 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    gRtcState.f_0 = 1;
    OS_RestoreIrq(saved);
    gRtcState.f_14 = 1;
    gRtcState.f_18 = 0;
    gRtcState.f_8 = (int)time;
    gRtcState.f_4 = (int)callback;
    gRtcState.f_10 = arg;
    int result = RTCi_ReadRawTimeAsync();
    return (result != 0) ? 0 : 3;
}
