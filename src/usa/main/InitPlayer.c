#include <nnsys/snd.h>

#include "../game/library_objects.h"

extern void NNSi_SndFaderInit(SndFader *fader);

void InitPlayer(SndSeqPlayer *player) {
    player->unk2e = 0;
    player->started = 0;
    player->startPending = 0;
    player->seqType = 0;
    player->decibel = 0;
    player->initialVolume = 0x7f;
    player->volume = 0x7f;
    NNSi_SndFaderInit(&player->fader);
    NNSi_SndFaderSet(&player->fader, 0x7f00, 1);
}
