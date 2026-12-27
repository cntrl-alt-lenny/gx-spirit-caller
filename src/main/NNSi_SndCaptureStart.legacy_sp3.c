#include <nitro/os_cache.h>
#include <nnsys/snd.h>

typedef struct {
    int f0, f4, f8, fc;
} T_0208b0d0;
struct Func0208b0a4Self {
    int f0, f4, f8, f12;
};

typedef struct Context {
    int active, mode, kind;
    char *first, *second;
    unsigned int size;
    int count, index;
    int mask, mask2, mask3, slot;
    int divisor;
    void (*callback)(char *, char *, int, int, int);
    int extra;
    union {
        T_0208b0d0 initial;
        struct Func0208b0a4Self ramp;
    } sub;
    int field4c, height;
} Context;

extern Context data_021a524c;
extern void NNS_SndFreeAlarm(int bit);
extern int NNS_SndAllocAlarm(void);
extern void NNS_SndUnlockCapture(unsigned int mask);
extern int NNS_SndLockCapture(int);
extern int NNS_SndLockChannel(int mask);
extern void AlarmCallback_capture(void *);
extern void NNSi_SndFaderInit(T_0208b0d0 *);
extern void SND_SetOutputSelector(int, int, int, int);
extern void SND_SetupChannelPcm(int channel, int format, int data, int, int, int words, int, int,
        int, int);
extern void SND_SetupAlarm(int slot, int delay, int interval, void (*)(void *), void *);
extern void SND_SetupCapture(int capture, int, int buffer, int words, int, int, int);
extern void SND_StartTimer(int channels, int capture, int alarms, int);
extern unsigned int _u32_div_f(unsigned int, unsigned int);

int NNSi_SndCaptureStart(int mode, char *a, char *b, unsigned int size, int kind, int x, int y,
    int flag, int divisor1, int height, int p, int q, int divisor2, void (*enabled)(char *, char *,
    int, int, int), int extra) {
    int mask = 0, slot = -1, width, offset, is8;

    enum {
        PCM8, PCM16
    } fmt;
    int inv;
    unsigned int length;
    Context *s = &data_021a524c;

    DC_FlushRange(a, size);
    DC_FlushRange(b, size);
    is8 = kind == 1;
    width = 0xffb0ff / divisor1;
    if (enabled != 0) {
        int blocks;
        unsigned int amount = size;

        if (!is8) {
            amount >>= 1;
        }
        width = (width + 16) & ~31;
        blocks = width >> 5;
        offset = blocks * _u32_div_f(amount, divisor2);
        length = 32;
        if (!is8) {
            length >>= 1;
        }
        length *= blocks;
    }
    fmt = is8 ? PCM8 : PCM16;
    inv = is8 ? 1 : 0;
    if (mode != 2) {
        mask = 10;
    }
    if (enabled != 0) {
        slot = NNS_SndAllocAlarm();
        if (slot < 0) {
            return 0;
        }
    }
    if (!NNS_SndLockCapture(3)) {
        if (slot >= 0) {
            NNS_SndFreeAlarm(slot);
        }
        return 0;
    }
    if (!NNS_SndLockChannel(10)) {
        if (slot >= 0) {
            NNS_SndFreeAlarm(slot);
        }
        NNS_SndUnlockCapture(3);
        return 0;
    }
    SND_SetupChannelPcm(1, fmt, (int)a, flag ? 1 : 2, 0, size >> 2, height, 0, width, p);
    SND_SetupCapture(0, inv, (int)a, size >> 2, flag, x, y);
    SND_SetupChannelPcm(3, fmt, (int)b, flag ? 1 : 2, 0, size >> 2, height, 0, width, q);
    SND_SetupCapture(1, inv, (int)b, size >> 2, flag, x, y);
    if (slot >= 0) {
        SND_SetupAlarm(slot, offset + length, offset, AlarmCallback_capture, s);
    }
    if (mode == 1) {
        SND_SetOutputSelector(1, 2, 1, 1);
    }
    SND_StartTimer(mask, 3, slot >= 0 ? 1 << slot : 0, 0);
    s->active = 1;
    s->mode = mode;
    s->mask = 10;
    s->mask2 = mask;
    s->mask3 = 3;
    s->slot = slot;
    s->kind = kind;
    s->first = a;
    s->second = b;
    s->size = size;
    s->count = _u32_div_f(size, divisor2);
    s->index = 0;
    s->divisor = divisor2;
    s->callback = enabled;
    s->extra = extra;
    s->height = height;
    NNSi_SndFaderInit(&s->sub.initial);
    NNSi_SndFaderSet(&s->sub.ramp, height << 8, 1);
    s->field4c = 0;
    return 1;
}
