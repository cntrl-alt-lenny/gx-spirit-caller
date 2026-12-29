#include "../game/sequence_player.h"
#include "../game/sound_resources.h"

void NNS_SndFreeAlarm(int bit) {
    gSndAlarmUseMask &= ~(1u << bit);
}
