#include "../game/ov012_core.h"

/* The mail button: its animation, and -1 because the animation runs. Nothing is known to use the
 * others. */
const ButtonAnimation gOv012_ButtonAnimations[6] = {
    { ANIMATION_MAIL_BUTTON, (u8)FRAME_RUNNING },
    { 0, 0 }, { 0, 0x10 }, { 0, 0 }, { 8, 0 }, { 0, 0 },
};
