#include "../game/sound_files.h"
#include "../game/sound_stream.h"
#include "../game/sound.h"

/* Has the block of the stream's header been read? */
int Sound_IsStreamHeaderLoaded(SoundStreamPlayer *player) {
    SoundStrmInfo *info;
    SoundArcBlock *block;

    if (player == 0) {
        return 0;
    }
    info = NNS_SndArcGetStrmInfo(player->strmNo);
    if (info == 0) {
        return 0;
    }
    block = Sound_FindArchiveBlock(info->fileId);
    if (block == 0) {
        return 0;
    }
    return block->state == SOUND_BLOCK_READY;
}
