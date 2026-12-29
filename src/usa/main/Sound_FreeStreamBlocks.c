#include "../game/sound_stream.h"
#include "../game/sound.h"

void Sound_FreeStreamBlocks(SoundStreamPlayer *p) {
    if (p->cursors) {
        Sound_FreeArchiveBlock(p->cursors, 0);
        p->cursors = 0;
    }
    if (p->waveBuffer) {
        Sound_FreeArchiveBlock(p->waveBuffer, 0);
        p->waveBuffer = 0;
    }
    if (p->ringBuffer) {
        Sound_FreeArchiveBlock(p->ringBuffer, 0);
        p->ringBuffer = 0;
    }
    if (p->extraBuffer) {
        Sound_FreeArchiveBlock(p->extraBuffer, 0);
        p->extraBuffer = 0;
    }
}
