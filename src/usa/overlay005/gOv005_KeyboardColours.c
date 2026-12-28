#include "../game/ov005_local.h"

/* Blue colours for the cursor, and the area of a key. Ov005_AddKeyboardSprites only reads the
 * colours and Ov005_ReadKeyboardInput only the key, so these may have been two objects. */
const struct {
    u16 colours[4];
    Button key;
    u16 pad12;
} gOv005_KeyboardColours = { { 0x4080, 0x7e40, 0x7f20, 0x7f60 }, { 0, 0, 17, 15, 2, 2 } };
