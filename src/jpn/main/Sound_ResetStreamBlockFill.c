#include "../game/sound.h"

/* Zeroes a cursor's three counts of samples in the buffer. */
void Sound_ResetStreamBlockFill(SoundStreamCursor *cursor) {
    cursor->filled = 0;
    cursor->filled1 = 0;
    cursor->filled0 = 0;
}
