#include "game/sound_capture.h"
#include "game/sound_files.h"
#include "game/sound_load.h"
#include "game/sound_stream.h"
#include <nitro/mi.h>
#include "game/sound.h"
#include "game/library_objects.h"

extern int Mod(int, int);

/* Start at the requested time rounded down to a multiple of 1016 samples. Return 0 if the
 * header block is missing or setup fails. */
int Sound_StartStream(SoundStreamPlayer *player) {
    SoundStrmInfo *info;
    int result = 0;
    SoundArcBlock *block;
    SoundStreamCursor *cursor;
    unsigned int sample;
    int i, j;
    unsigned char *row;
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
            cursor = player->cursors;
            start = sample - Mod(sample, 1016);
            for (i = 0; i < 2; i++, cursor++) {
                cursor->pos = start;
                cursor->blockCount = 0;
                cursor->filled = 0;
                /* row advances one channel, as in Sound_ReadStreamPcm. Plain channels[j] is the
                 * same code with two registers exchanged. */
                for (j = 0, row = (unsigned char *)cursor; j < 2; j++) {
                    SoundStreamChannel *channel = &((SoundStreamCursor *)row)->channels[0];

                    channel->offset = start;
                    channel->filled = 0;
                    channel->block = 0xffff;    /* no block read yet */
                    row += sizeof(*channel);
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
                player->data->slots[i].key = 0;
                player->data->slots[i].adpcm.channel = 0xff;
            }
            player->endCountdown = 0;
            player->nextAdpcmSlot = 0;
            player->pos = NNS_SndArcGetFileOffset(info->fileId);
            player->archiveVolume = info->volume;
            player->channelCount = player->header->channelCount;
            player->queuedCount = 0;
            player->decodeAdpcm = player->unkc2 = 0;
            player->sampleBytes = 2;
            player->blockStep = 0x100;
            switch (player->header->waveType) {
            case 0:         /* 8-bit samples */
                player->blockStep = 0x200;
                format = 0;
                player->sampleBytes = 1;
                player->blockSamples = 0x200;
                player->channelOffset = player->header->lastBlockBytes;
                player->end = player->header->sampleCount;
                break;
            case 1:         /* 16-bit samples */
                player->blockSamples = 0x100;
                format = 1;
                player->channelOffset = player->header->lastBlockBytes;
                player->end = player->header->sampleCount;
                break;
            case 2:         /* ADPCM, decoded to 16 bits here */
                format = 1;
                player->decodeAdpcm = 1;
                player->blockSamples = player->header->blockSamples;
                player->channelOffset = player->header->blockBytes;
                header = player->header;
                count = header->blockCount;
                samples = header->blockSamples * (count - 1);
                player->end = samples + header->lastBlockSamples;
                break;
            case 16:        /* in blocks like 2, but not decoded */
                format = 1;
                player->blockSamples = player->header->blockSamples;
                player->channelOffset = player->header->blockBytes;
                header = player->header;
                count = header->blockCount;
                samples = header->blockSamples * (count - 1);
                player->end = samples + header->lastBlockSamples;
                break;
            default:
                goto unsupportedWaveType;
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
unsupportedWaveType:
    return result;
}
