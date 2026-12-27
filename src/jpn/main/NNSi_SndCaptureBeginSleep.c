#include <nitro/snd.h>

typedef struct {
    void *field_0;
    char pad_4[0x24 - 4];
    int field_24;
    int field_28;
    int field_2c;
} data_021a524c_0208881c_t;

extern data_021a524c_0208881c_t data_021a516c;
extern void SND_StopTimer(int channels, int capture, unsigned int alarms, int a3);

void NNSi_SndCaptureBeginSleep(void) {
    data_021a524c_0208881c_t *p = &data_021a516c;
    unsigned int mask;
    int result;

    if (p->field_0 == 0) {
        return;
    }

    mask = (p->field_2c >= 0) ? (1u << p->field_2c) : 0;
    SND_StopTimer(p->field_24, p->field_28, mask, 0);
    result = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(result);
}
