/* Only one request can be pending at a time. */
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

extern data_t data_021a8358;
extern int RTCi_ReadRawDateAsync(void);

int RTC_GetDateAsync(void *date, void (*callback)(void), int arg) {
    int saved = OS_DisableIrq();
    if (data_021a8358.f_0 != 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    data_021a8358.f_0 = 1;
    OS_RestoreIrq(saved);
    data_021a8358.f_14 = 0;
    data_021a8358.f_18 = 0;
    data_021a8358.f_8 = (int)date;
    data_021a8358.f_4 = (int)callback;
    data_021a8358.f_10 = arg;
    return (RTCi_ReadRawDateAsync() != 0) ? 0 : 3;
}
