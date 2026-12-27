/* RTC_GetTimeAsync: one-shot init guard on data_021a8438.f_0. If already
 * initialized, return 1. Otherwise mark it, populate the remaining
 * fields from a0..a2, run RTCi_ReadRawTimeAsync, and translate its result to
 * 3 (failure) or 0 (success).
 */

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

extern data_t data_021a8438;
extern int RTCi_ReadRawTimeAsync(void);

int RTC_GetTimeAsync(int time, int callback, int a2) {
    int saved = OS_DisableIrq();
    if (data_021a8438.f_0 != 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    data_021a8438.f_0 = 1;
    OS_RestoreIrq(saved);
    data_021a8438.f_14 = 1;
    data_021a8438.f_18 = 0;
    data_021a8438.f_8 = time;
    data_021a8438.f_4 = callback;
    data_021a8438.f_10 = a2;
    int result = RTCi_ReadRawTimeAsync();
    return (result != 0) ? 0 : 3;
}
