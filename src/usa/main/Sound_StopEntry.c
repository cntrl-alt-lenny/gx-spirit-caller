#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_load.h"
#include "../game/sound_playback.h"
#include "../game/library_objects.h"

typedef struct Obj Obj;

#include "../game/sound_state.h"
extern void Sound_DoNothing(void);
extern void Sound_StopEntryStream(struct SoundStreamPlayer **p, int fadeFrames);
extern void Snd_WaitForChannelStop(Obj *handle);

void Sound_StopEntry(SoundEntry *p, int frames) {
    int kind;

    if (p->number < 0) return;
    if (p->state & 0x4003) frames = 0;
    p->state &= ~0x101f;
    kind = (p->id >> 20) & 15;
    if (frames == 0) {
        switch (kind) {
        case 1:
            NNS_SndPlayerStopSeq(&p->sequence, 0);
            NNS_SndHandleReleaseSeq(&p->sequence);
            Sound_FlushCommandsAndWait();
            Sound_ReleaseEntryData(p);
            break;
        case 3:
            NNS_SndPlayerStopSeq(&p->sequence, 0);
            NNS_SndHandleReleaseSeq(&p->sequence);
            Sound_FlushCommandsAndWait();
            Sound_ReleaseEntryData(p);
            break;
        case 2:
            NNS_SndPlayerStopSeq(&p->sequence, 0);
            NNS_SndHandleReleaseSeq(&p->sequence);
            Sound_FlushCommandsAndWait();
            Sound_ReleaseEntryData(p);
            break;
        case 4:
            Sound_StopEntryStream(&p->stream, 0);
            Sound_ReleaseEntryData(p);
            break;
        case 5:
            NNS_SndWaveOutStop(p->handle);
            NNS_SndWaveOutFreeChannel(p->handle);
            Snd_WaitForChannelStop(p->handle);
            break;
        }
        Sound_UpdateEntryOrder(p, 1);
        p->number = -1;
        p->load = 0;
        p->slot = p->sameOrder = -1;
        p->rangeOrder = -1;
        p->requestedIndex = 0;
        p->id = 0;
        p->state = 0;
        p->vowData = (void *)(p->link = 0);
        Sound_UpdateCurrentMusicSlot();
        Sound_DoNothing();
    } else {
        p->state |= 0x400;
        switch (kind) {
        case 1:
        case 2:
        case 3:
            NNS_SndPlayerStopSeq(&p->sequence, frames);
            Snd_SetChannelPriority(&p->sequence, 0);
            break;
        case 4:
            Sound_StopEntryStream(&p->stream, frames);
            break;
        case 5:
            Sound_StartLinearRamp(&p->waveVolume, 0, frames);
            break;
        }
    }
}
