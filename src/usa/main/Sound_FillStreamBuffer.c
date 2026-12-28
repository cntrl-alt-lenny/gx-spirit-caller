#include "../game/sound.h"

extern int Sound_ReadStreamAdpcmBlock(SoundStreamPlayer *self, int index);
extern int Sound_DecodeAdpcmSamples(SoundStreamPlayer *self, void **buffers, int index);
extern int Sound_ReadStreamPcm(SoundStreamPlayer *self, void **buffers, int index);

/* Cursor 0 can defer an unfinished fill. Cursor 1 retries until full or an ADPCM read fails. */
int Sound_FillStreamBuffer(SoundStreamPlayer *player, void **dest, int index) {
    SoundStreamCursor *cursor = &player->cursors[index];

    if (player->decodeAdpcm != 0) {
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
