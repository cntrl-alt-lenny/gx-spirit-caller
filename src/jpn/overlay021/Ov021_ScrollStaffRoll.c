#include "../game/ov021_core.h"

#define FIRST_SCROLL 105            /* frames */
#define FIRST_PICTURE 390
#define PICTURE_LENGTH 555          /* of which it is shown for 465 */
#define SCROLL_AFTER_LINES 224
#define WAIT_AFTER_LINES 795        /* then a key or a touch ends the credits */

/* One frame of the roll: moves the names, draws the next one in time, and changes the picture.
 * The script does the fading; this only sends it flags. */
int Ov021_ScrollStaffRoll(StaffRoll *roll) {
    int flags = Script_GetSharedValue(SHARED_ROLL_FLAGS);

    roll->frames++;
    if (flags & ROLL_NO_MORE_LINES) {
        roll->framesAfterLines++;
    }
    if (roll->frames >= FIRST_SCROLL && roll->framesAfterLines < SCROLL_AFTER_LINES) {
        if (++roll->scrollTimer >= 2) {
            roll->scrollTimer = 0;
            if (--roll->scroll < 0) {
                roll->scroll = 255;
            }
            if (++roll->scrolledPixels >= 16) {
                roll->scrolledPixels = 0;
                if (roll->nextLine < roll->lineCount) {
                    Ov021_DrawStaffRollLine(roll, roll->nextRow, roll->nextLine);
                } else {
                    Ov021_DrawStaffRollLine(roll, roll->nextRow, -1);
                    flags |= ROLL_NO_MORE_LINES;
                }
                if (++roll->nextRow >= ROLL_ROWS) {
                    roll->nextRow = 0;
                }
                roll->nextLine++;
            }
        }
    }
    REG_DB_BG3OFS = ((-roll->scroll << 16) & 0x01ff0000) | 0x1f8;

    if (roll->frames >= FIRST_PICTURE) {
        int time = roll->frames - FIRST_PICTURE;
        int picture = time / PICTURE_LENGTH;
        int pictureTime = time % PICTURE_LENGTH;

        flags &= ~(ROLL_SHOW_PICTURE | ROLL_HIDE_PICTURE);
        if (picture >= 0 && picture < ROLL_PICTURES) {
            if (pictureTime == 0) {
                Script_SetSharedValue(SHARED_ROLL_PICTURE, gOv021_RollPictures[picture]);
                flags |= ROLL_SHOW_PICTURE;
            } else if (pictureTime == 465) {
                flags |= ROLL_HIDE_PICTURE;
            }
        }
    }
    {
        u16 pressed = gKeys.pressed;

        if (roll->framesAfterLines >= WAIT_AFTER_LINES) {
            if ((pressed & (KEY_A | KEY_START)) || Touch_IsReleased()) {
                flags |= ROLL_END;
            }
        }
    }
    Script_SetSharedValue(SHARED_ROLL_FLAGS, flags);
    return 1;
}
