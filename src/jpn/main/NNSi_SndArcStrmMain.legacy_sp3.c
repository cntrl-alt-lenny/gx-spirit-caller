#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_files.h"
#include <nnsys/snd.h>
#include "../game/library_objects.h"

extern SndArcStrmPlayer gSndArcStrmPlayers[];
extern const short gSndVolumeTenthDb[128]; /* tenths of a decibel for a volume of 0 to 127 */

/* Combine the initial level and fade in tenths of a decibel. */
void NNSi_SndArcStrmMain(void) {
    int i;
    int initialDecibel;
    SndArcStrmPlayer *player = gSndArcStrmPlayers;

    for (i = 0; i < SND_ARC_STRM_PLAYER_COUNT; i++, player++) {
        if (player->flags.active) {
            if (player->unk114 == 0) {
                Snd_StopStreamPlayer(player);
            } else {
                if (player->flags.startRequested && player->prepared != 0) {
                    NNS_SndStrmStart(&player->strm);
                    player->flags.playing = 1;
                    player->flags.startRequested = 0;
                }
                if (player->flags.playing) {
                    NNSi_SndFaderUpdate(&player->fader);
                    initialDecibel = gSndVolumeTenthDb[player->initialVolume];
                    {
                        int volume = NNSi_SndFaderGet(&player->fader); /* 8 fraction bits */
                        int decibel = gSndVolumeTenthDb[volume >> 8];

                        decibel += initialDecibel;
                        if (decibel != player->decibel) {
                            NNS_SndStrmSetVolume(&player->strm, decibel);
                            player->decibel = decibel;
                        }
                    }
                    if (player->flags.fadingOut && NNSi_SndFaderIsFinished(&player->fader)) {
                        Snd_StopStreamPlayer(player);
                    }
                }
            }
        }
    }
}
