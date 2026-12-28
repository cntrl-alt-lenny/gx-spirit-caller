#include "../game/sound.h"

extern int Sound_ReadStreamAdpcmBlock(SoundStreamPlayer *player, int index);
extern int Sound_DecodeAdpcmSamples(SoundStreamPlayer *player, short **buffers, int index);
extern int Sound_ReadStreamPcm(SoundStreamPlayer *player, char **buffers, int index);

/* Fills dest from cursor number index. With index 0 returns 0 when the fill fails; with any other
 * index it tries again (with unkbf set, as long as Sound_ReadStreamAdpcmBlock succeeds). */
int Sound_FillStreamBuffer(SoundStreamPlayer *player, void **dest, int index) {
    SoundStreamCursor *cursor = &player->cursors[index];

    if (player->unkbf != 0) {
        for (;;) {
            if (Sound_ReadStreamAdpcmBlock(player, index) == 0) {
                return 0;
            }
            if (Sound_DecodeAdpcmSamples(player, (short **)dest, index) != 0) {
                func_0203b664(player, cursor);
                return 1;
            }
            if (index == 0) {
                return 0;
            }
        }
    } else {
        for (;;) {
            if (Sound_ReadStreamPcm(player, (char **)dest, index) != 0) {
                break;
            }
            if (index == 0) {
                return 0;
            }
        }
        Sound_ResetStreamBlockFill(cursor);
        func_0203b664(player, cursor);
        return 1;
    }
}
