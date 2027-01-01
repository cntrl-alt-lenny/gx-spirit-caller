#include "../game/sound_memory.h"
#include "../game/sound_player_data.h"
#include "../game/sound_capture.h"
#include "../game/sound_load.h"
#include "../game/sound_playback.h"
#include "../game/library_objects.h"

#include "../game/sound.h"

void Sound_UpdateStreams(void) {
    int i;
    SoundStreamPlayer *player = gSoundStreamPlayers;
    int changed;
    int value;

    if (gSoundStreamWork.unk0 != 0) {
        gSoundStreamWork.unk0 = 0;
    }
    for (i = 0; i < SOUND_STREAM_PLAYER_COUNT; i++, player++) {
        if (!(player->flags & SOUND_STREAM_IN_USE) || (player->flags & SOUND_STREAM_STOPPED) ||
            (player->flags & SOUND_STREAM_NOT_STARTED) || !(player->flags & SOUND_STREAM_PREPARED)) {
            continue;
        }
        changed = 0;
        if (Sound_StepLinearRamp(&player->fade)) {
            if ((player->flags & SOUND_STREAM_FADE_STOP) && player->fade.current == 0) {
                player->flags |= SOUND_STREAM_STOPPED | SOUND_STREAM_ENDED;
                continue;
            }
            changed = 1;
        }
        if (Sound_StepLinearRamp(&player->volume)) {
            changed = 1;
        }
        if (changed) {
            value = (((player->archiveVolume * 0x40a0) >> 14) *
                     (((player->volume.current >> 8) * 0x40a0) >> 14)) >> 7;
            value = (value * (((player->fade.current >> 8) * 0x40a0) >> 14)) >> 7;
            if (value > 127) {
                value = 127;
            }
            NNS_SndStrmSetVolume((SndStrm *)player->strm, gSndVolumeTenthDb[value]);
        }
        if (Sound_StepLinearRamp(&player->pan)) {
            value = player->pan.current >> 8;
            if (player->header->channelCount == 2) {
                if (value >= 64) {
                    NNS_SndStrmSetChannelPan((SndStrm *)player->strm, 0, (value - 64) << 1);
                    NNS_SndStrmSetChannelPan((SndStrm *)player->strm, 1, 127);
                } else {
                    NNS_SndStrmSetChannelPan((SndStrm *)player->strm, 0, 0);
                    NNS_SndStrmSetChannelPan((SndStrm *)player->strm, 1, value << 1);
                }
            } else {
                NNS_SndStrmSetChannelPan((SndStrm *)player->strm, 0, value);
            }
        }
    }
}
