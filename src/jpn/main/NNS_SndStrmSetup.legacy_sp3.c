#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include <nitro/os_irq.h>
#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern int _u32_div_f(int a, int b);

int NNS_SndStrmSetup(SndStrm *stream, int format, int waveBuffer, int totalBytes,
    int ticksPerSample, int blocksPerBuffer, SndStrmCallback callback, void *arg) {
    int alarmInterval;
    int irq;
    int i;

    if ((((int)(stream->flags << 31)) >> 31) != 0) {
        NNS_SndStrmStop(stream);
    }
    {
        int unitsPerBlock = _u32_div_f(totalBytes, stream->channelCount * (blocksPerBuffer << 5));
        int samples;

        stream->bufferSize = (unitsPerBlock * blocksPerBuffer) << 5;
        samples = stream->bufferSize;
        if (format == 1) {
            samples = (unsigned int)samples >> 1;
        }
        alarmInterval = _u32_div_f(ticksPerSample * samples, blocksPerBuffer);
    }
    stream->alarmNo = NNS_SndAllocAlarm();
    if (stream->alarmNo < 0) {
        return 0;
    }
    for (i = 0; i < stream->channelCount; i++) {
        int channel = stream->channelNo[i];

        gNNS_SndStrmChannels[channel].buffer = waveBuffer + stream->bufferSize * i;
        gNNS_SndStrmChannels[channel].volumeOffset = 0;
        SND_SetupChannelPcm(channel, format, gNNS_SndStrmChannels[channel].buffer, 1, 0,
            (unsigned int)stream->bufferSize >> 2, 0x7f, 0, ticksPerSample << 5, 0x40);
    }
    SND_SetupAlarm(stream->alarmNo, alarmInterval, alarmInterval, AlarmCallback_stream, stream);
    NNS_FndAppendListObject(&gSndStrmList, stream);
    stream->format = format;
    stream->interval = blocksPerBuffer;
    stream->callback = callback;
    stream->callbackArg = arg;
    stream->curBlock = 0;
    stream->volume = 0;
    stream->flags = (stream->flags & ~SND_STRM_SET_UP) | SND_STRM_SET_UP;
    irq = OS_DisableIrq();
    /* With one block, the call at set-up fills the whole buffer. */
    stream->interval = 1;
    StrmCallback(stream, 0);
    stream->interval = blocksPerBuffer;
    OS_RestoreIrq(irq);
    return 1;
}
