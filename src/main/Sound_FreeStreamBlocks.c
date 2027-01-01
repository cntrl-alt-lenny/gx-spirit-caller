#include "game/sound_stream.h"
#include "game/sound.h"

void Sound_FreeStreamBlocks(SoundStreamPlayer *player) {
    if (player->cursors) {
        Sound_FreeArchiveBlock(player->cursors, 0);
        player->cursors = 0;
    }
    if (player->waveBuffer) {
        Sound_FreeArchiveBlock(player->waveBuffer, 0);
        player->waveBuffer = 0;
    }
    if (player->ringBuffer) {
        Sound_FreeArchiveBlock(player->ringBuffer, 0);
        player->ringBuffer = 0;
    }
    if (player->extraBuffer) {
        Sound_FreeArchiveBlock(player->extraBuffer, 0);
        player->extraBuffer = 0;
    }
}
