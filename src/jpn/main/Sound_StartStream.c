#include <nitro/mi.h>
#include "../game/sound.h"
#include "../game/library_objects.h"

/* A cursor as the set-up loop sees it: its head and the two channels, 12 bytes apart. */
typedef struct {
    int pos;
    unsigned short count, block;
    int unk8;
} CursorPart;

/* The 16 entries that follow the two cursors. */
typedef struct {
    int value;
    unsigned char unk4[3];
    unsigned char flag;
} CursorEntry;

extern int Mod(int, int);
extern void *NNS_SndArcGetStrmInfo(int strm);
extern unsigned int NNS_SndArcGetFileOffset(unsigned int file);
extern int Sound_AllocStreamChannels(SoundStreamPlayer *player);
extern void Sound_ReleaseStreamChannels(SoundStreamPlayer *player);
extern int NNS_SndStrmSetup(SndStrm *strm,int format, int buffer, int size, int timer,
                            int interval, SndStrmCallback callback, void *arg);
/* The stream's callback. */
extern void Sound_QueueStreamRefill(int status, int channelCount, void **buffers,
                                    unsigned int length, int format, void *arg);
extern void NNS_SndStrmSetChannelPan(SndStrm *strm, int channel, int pan);
extern int NNS_SndStrmStart(SndStrm *strm);
extern void Sound_SetStreamVolume(SoundStreamPlayer *player, int volume, unsigned short frames);

/* Starts a prepared player, from player->pos milliseconds on. Needs the block of the stream's
 * header; returns 0 without it or when the stream cannot be set up. */
int Sound_StartStream(SoundStreamPlayer *player) {
    SoundStrmInfo *info;
    int result = 0;
    SoundArcBlock *block;
    unsigned char *p;
    unsigned int sample;
    int i, j;
    CursorPart *part;
    int start;
    SoundStreamHeader *header;
    int format;
    int count, samples;

    info = NNS_SndArcGetStrmInfo(player->strmNo);
    if (info != 0) {
        block = Sound_FindArchiveBlock(info->fileId);
        if (block != 0) {
            player->header = (SoundStreamHeader *)SOUND_BLOCK_DATA(block);
            sample = (player->header->sampleRate * player->pos) / 1000;
            p = (unsigned char *)player->cursors;
            start = sample - Mod(sample, 0x3f8);
            for (i = 0; i < 2; i++, p += sizeof(SoundStreamCursor)) {
                ((CursorPart *)p)->pos = start;
                ((CursorPart *)p)->count = 0;
                j = 0;
                part = (CursorPart *)p;
                ((CursorPart *)p)->block = 0;
                for (; j < 2; j++) {
                    part[1].pos = start;
                    part[1].count = 0;
                    part[1].block = 0xffff;
                    part++;
                }
            }
            player->cursors->blockCount = 3;
            player->fade.current = player->fade.target = 127 << 8;
            player->fade.frames = 0;
            player->volume.current = 0;
            player->volume.target = 127 << 8;
            player->volume.frames = 0;
            player->pan.current = player->pan.target = 64 << 8;
            player->pan.frames = 0;
            for (i = 0; i < 16; i++) {
                ((CursorEntry *)((unsigned char *)player->cursors + 0x40))[i].value = 0;
                ((CursorEntry *)((unsigned char *)player->cursors + 0x40))[i].flag = 0xff;
            }
            player->endCountdown = 0;
            player->unkb4 = 0;
            player->pos = NNS_SndArcGetFileOffset(info->fileId);
            player->unkbd = info->unk4;
            player->channelCount = player->header->channelCount;
            player->queuedCount = 0;
            player->unkbf = player->unkc2 = 0;
            player->sampleBytes = 2;
            player->blockStep = 0x100;
            switch (player->header->waveType) {
            case 0:
                player->blockStep = 0x200;
                format = 0;
                player->sampleBytes = 1;
                player->blockSamples = 0x200;
                player->channelOffset = player->header->lastBlockBytes;
                player->end = player->header->sampleCount;
                break;
            case 1:
                player->blockSamples = 0x100;
                format = 1;
                player->channelOffset = player->header->lastBlockBytes;
                player->end = player->header->sampleCount;
                break;
            case 2:
                format = 1;
                player->unkbf = 1;
                player->blockSamples = player->header->blockSamples;
                player->channelOffset = player->header->blockBytes;
                header = player->header;
                count = header->blockCount;
                samples = header->blockSamples * (count - 1);
                player->end = samples + header->lastBlockSamples;
                break;
            case 16:
                format = 1;
                player->blockSamples = player->header->blockSamples;
                player->channelOffset = player->header->blockBytes;
                header = player->header;
                count = header->blockCount;
                samples = header->blockSamples * (count - 1);
                player->end = samples + header->lastBlockSamples;
                break;
            default:
                goto done;
            }
            if (Sound_AllocStreamChannels(player)) {
                MIi_CpuClearFast(0, player->waveBuffer, player->channelCount << 11);
                result = NNS_SndStrmSetup((SndStrm *)player->strm, format, (int)player->waveBuffer,
                                          player->channelCount << 11, player->header->timer, 4,
                                          Sound_QueueStreamRefill, player);
                if (result == 0) {
                    Sound_ReleaseStreamChannels(player);
                } else {
                    NNS_SndStrmSetChannelPan((SndStrm *)player->strm, 0, 64);
                    if (player->header->channelCount == 2) {
                        NNS_SndStrmSetChannelPan((SndStrm *)player->strm, 0, 0);
                        NNS_SndStrmSetChannelPan((SndStrm *)player->strm, 1, 127);
                    }
                    player->flags &= ~SOUND_STREAM_NOT_STARTED;
                    NNS_SndStrmStart((SndStrm *)player->strm);
                    Sound_SetStreamVolume(player, 127, 0);
                }
            }
        }
    }
done:
    return result;
}
