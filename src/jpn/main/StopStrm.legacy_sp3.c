#include <nnsys/snd.h>
#include "../game/library_objects.h"

extern void Snd_StopStreamPlayer(SndArcStrmPlayer *player);

/* Stops a stream: at once when it does not play or frames is 0, else after a fade out. */
void StopStrm(SndArcStrmPlayer *player, int frames) {
    int playing = player->flags.playing;

    if (playing == 0) {
        Snd_StopStreamPlayer(player);
        return;
    }
    if (frames == 0) {
        Snd_StopStreamPlayer(player);
        return;
    }
    NNSi_SndFaderSet(&player->fader, 0, frames);
    player->flags.fadingOut = 1;
    player->unk150 = 0;
}
