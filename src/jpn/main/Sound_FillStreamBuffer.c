#include "../game/sound.h"

extern int Sound_ReadStreamAdpcmBlock(SoundStreamPlayer *player, int index);
extern int Sound_DecodeAdpcmSamples(SoundStreamPlayer *player, void **buffers, int index);
extern int Sound_ReadStreamPcm(SoundStreamPlayer *player, void **buffers, int index);

/* Fills dest from cursor number index. With index 0 returns 0 when the fill fails; with any other
 * index it tries again (with unkbf set, as long as Sound_ReadStreamAdpcmBlock succeeds). */
int Sound_FillStreamBuffer(SoundStreamPlayer *player, void **dest, int index) {
    SoundStreamCursor *cursor = &player->cursors[index];

    if (player->unkbf != 0) {
        for (;;) {
            if (Sound_ReadStreamAdpcmBlock(player, index) == 0) {
                return 0;
            }
            if (Sound_DecodeAdpcmSamples(player, dest, index) != 0) {
                Sound_ApplyPendingStreamCursor(player, cursor);
                return 1;
            }
            if (index == 0) {
                return 0;
            }
        }
    } else {
        for (;;) {
            if (Sound_ReadStreamPcm(player, dest, index) != 0) {
                break;
            }
            if (index == 0) {
                return 0;
            }
        }
        Sound_ResetStreamBlockFill(cursor);
        Sound_ApplyPendingStreamCursor(player, cursor);
        return 1;
    }
}
