#include "../game/ov012_core.h"

/* The size of the mail button, and behind it the animations of the outlines by object, from the
 * door on: Ov012_DrawOutline reads them. Nothing is known to use the other bytes. */
const ButtonSizes gOv012_ButtonSizes = {
    .sizes = { { 28, 20 } },
    .unk04 = { 2, 1, 60 },
    .outlines = { { 5, 1, 4, 0, 3, 2 } },
    .unk16 = { 0x20, 0x40, 0x40, 0x40, 0x40, 0x40 },
    .unk1c = { 0x1d680, 0x40 },
};
