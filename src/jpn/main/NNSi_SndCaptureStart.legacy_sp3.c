#include <nitro/os_cache.h>
#include <nnsys/snd.h>
#include "../game/library_objects.h"

/* The sound timers count at this rate. */
#define SND_TIMER_CLOCK 0xffb0ff

extern SndCapture gNNSi_SndCaptureState;
extern void NNS_SndFreeAlarm(int bit);
extern int NNS_SndAllocAlarm(void);
extern void NNS_SndUnlockCapture(unsigned int mask);
extern int NNS_SndLockCapture(int mask);
extern int NNS_SndLockChannel(int mask);
extern void AlarmCallback_capture(void *);
extern void NNSi_SndFaderInit(SndFader *fader);
extern void SND_SetOutputSelector(int leftSource, int rightSource, int channel1NotMixed,
    int channel3NotMixed);
extern void SND_SetupChannelPcm(int channel, int format, int data, int loop, int loopStart,
    int words, int volume, int volumeShift, int timer, int pan);
extern void SND_SetupAlarm(int slot, int delay, int interval, void (*)(void *), void *);
extern void SND_SetupCapture(int capture, int format, int buffer, int words, int loop, int unk5,
    int unk6);
extern void SND_StartTimer(int channels, int capture, int alarms, int);
extern unsigned int _u32_div_f(unsigned int, unsigned int);

/* Starts capturing into the two buffers and sets up channels 1 and 3 to play them; except for
 * SND_CAPTURE_TYPE_2 they start with it. With a callback an alarm goes off for each block. 0 if
 * the alarm, the captures or the channels are taken. */
int NNSi_SndCaptureStart(int type, char *left, char *right, unsigned int size, int format,
    int captureArg1, int captureArg2, int loop, int sampleRate, int volume, int leftPan,
    int rightPan, int blocksPerBuffer, SndCaptureCallback callback, int arg) {
    int timerChannels = 0, alarmNo = -1, timer, interval, is8;

    enum {
        CHANNEL_PCM8, CHANNEL_PCM16
    } channelFormat;
    int captureFormat;
    unsigned int delay;
    SndCapture *capture = &gNNSi_SndCaptureState;

    DC_FlushRange(left, size);
    DC_FlushRange(right, size);
    is8 = format == SND_CAPTURE_FORMAT_PCM8;
    timer = SND_TIMER_CLOCK / sampleRate;
    if (callback != 0) {
        int ticksPerSample; /* of the alarm, 32 times slower than the sound clock */
        unsigned int samples = size;

        if (!is8) {
            samples >>= 1;
        }
        timer = (timer + 16) & ~31;
        ticksPerSample = timer >> 5;
        interval = ticksPerSample * _u32_div_f(samples, blocksPerBuffer);
        delay = 32;
        if (!is8) {
            delay >>= 1;
        }
        delay *= ticksPerSample;
    }
    channelFormat = is8 ? CHANNEL_PCM8 : CHANNEL_PCM16;
    captureFormat = is8 ? 1 : 0;
    if (type != SND_CAPTURE_TYPE_2) {
        timerChannels = 1 << 1 | 1 << 3;
    }
    if (callback != 0) {
        alarmNo = NNS_SndAllocAlarm();
        if (alarmNo < 0) {
            return 0;
        }
    }
    if (!NNS_SndLockCapture(3)) {
        if (alarmNo >= 0) {
            NNS_SndFreeAlarm(alarmNo);
        }
        return 0;
    }
    if (!NNS_SndLockChannel(1 << 1 | 1 << 3)) {
        if (alarmNo >= 0) {
            NNS_SndFreeAlarm(alarmNo);
        }
        NNS_SndUnlockCapture(3);
        return 0;
    }
    SND_SetupChannelPcm(1, channelFormat, (int)left, loop ? 1 : 2, 0, size >> 2, volume, 0, timer,
        leftPan);
    SND_SetupCapture(0, captureFormat, (int)left, size >> 2, loop, captureArg1, captureArg2);
    SND_SetupChannelPcm(3, channelFormat, (int)right, loop ? 1 : 2, 0, size >> 2, volume, 0, timer,
        rightPan);
    SND_SetupCapture(1, captureFormat, (int)right, size >> 2, loop, captureArg1, captureArg2);
    if (alarmNo >= 0) {
        SND_SetupAlarm(alarmNo, interval + delay, interval, AlarmCallback_capture, capture);
    }
    if (type == SND_CAPTURE_EFFECT) {
        SND_SetOutputSelector(1, 2, 1, 1);
    }
    SND_StartTimer(timerChannels, 3, alarmNo >= 0 ? 1 << alarmNo : 0, 0);
    capture->active = 1;
    capture->type = type;
    capture->lockedChannels = 1 << 1 | 1 << 3;
    capture->timerChannels = timerChannels;
    capture->captureMask = 3;
    capture->alarmNo = alarmNo;
    capture->format = format;
    capture->buffer[0] = left;
    capture->buffer[1] = right;
    capture->bufferSize = size;
    capture->bytesPerBlock = _u32_div_f(size, blocksPerBuffer);
    capture->blockIndex = 0;
    capture->blocksPerBuffer = blocksPerBuffer;
    capture->callback = callback;
    capture->callbackArg = arg;
    capture->volume = volume;
    NNSi_SndFaderInit(&capture->fader);
    NNSi_SndFaderSet(&capture->fader, volume << 8, 1);
    capture->fadingOut = 0;
    return 1;
}
