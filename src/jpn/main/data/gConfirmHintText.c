#include "../../game/data_strings.h"

/* gConfirmHintText (12 bytes, 4-aligned): Shift-JIS UI hint string "START:決定" ("START: confirm").
 * Shift-JIS byte array, not a string literal -- project convention (gOv004_FriendCodeFormat.c). Not
 * const: original section is .data (delinks.txt line 4), not .rodata.
 */
char gConfirmHintText[12] = {
    0x53, 0x54, 0x41, 0x52, 0x54, 0x3a, 0x8c, 0x88, 0x92, 0xe8, 0x00, 0x00,
};
