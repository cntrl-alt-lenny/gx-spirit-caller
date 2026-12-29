#include "../game/sound_buffers.h"

#include "../game/sound.h"

extern signed char gSoundStreamChannelsUsed[];
extern int Snd_IsCaptureActive(void);
struct SndStrm;
extern int NNS_SndStrmAllocChannel(struct SndStrm *stream, int count, unsigned char *channels);

int Sound_AllocStreamChannels(SoundStreamPlayer *player) {
    unsigned int c;
    int i;
    int left;
    signed char *used;
    const unsigned char *p;

    player->hwChannel[0] = player->hwChannel[1] = 0xff;
    left = player->channelCount;
    used = gSoundStreamChannelsUsed;
    for (i = left - 1; i >= 0; i--) {
        p = gSoundStreamChannelOrder;
        if (Snd_IsCaptureActive() != 0) {
            p += 0x11;
        }
        for (;;) {
            c = *p;
            if (c == 0xff) {
                break;
            }
            if (used[c] == 0) {
                used[c] = 1;
                player->hwChannel[i] = c;
                left--;
                break;
            }
            p++;
        }
    }
    if (left != 0) {
        if (player->hwChannel[1] != 0xff) {
            used[player->hwChannel[1]] = 0;
        }
        if (player->hwChannel[0] != 0xff) {
            used[player->hwChannel[0]] = 0;
        }
        player->hwChannel[1] = 0xff;
        player->hwChannel[0] = 0xff;
        return 0;
    }
    return NNS_SndStrmAllocChannel((struct SndStrm *)player->strm, player->channelCount,
            player->hwChannel) != 0;
}
