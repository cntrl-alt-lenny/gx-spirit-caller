#include "../game/library_objects.h"

extern void SND_SetPlayerChannelPriority(int a, int b);

void Snd_SetChannelPriority(SndHandle *handle, int priority) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    SND_SetPlayerChannelPriority(player->playerNo, priority);
}
