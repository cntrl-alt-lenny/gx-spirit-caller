#include "../game/ov021_core.h"

/* SEQ_ENDING. Music numbers count the sequences that sound_data.sdat uses, then its streams; the
 * number of this one in the file is 48. */
#define MUSIC_ENDING 0x26

/* Clears the roll and starts the music. */
int Ov021_InitStaffRoll(StaffRoll *roll) {
    Fill32(0, &gOv021_StaffRoll, sizeof(StaffRoll));
    roll->state = 0;
    roll->timer = 0;
    Sound_PlayMusic(MUSIC_ENDING, 1, 0, -1);
    return 1;
}
