#include "../game/sound.h"

extern unsigned char gSoundStreamChannelsUsed[];

/* Gives the hardware channels of the player back. The index is signed: the original compares so. */
void Sound_ReleaseStreamChannels(SoundStreamPlayer *player) {
    int i = player->hwChannel[0];

    if (i < 0xff) {
        gSoundStreamChannelsUsed[i] = 0;
    }
    i = player->hwChannel[1];
    if (i < 0xff) {
        gSoundStreamChannelsUsed[i] = 0;
    }
}
