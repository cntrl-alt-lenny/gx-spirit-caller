#include "game/data_strings.h"

/* gConfirmHintText (12 bytes, 4-aligned): Shift-JIS UI hint string
 * "START:決定" ("START: confirm"). Reader: src/main/Scene_DrawConfirmHint.c:12,21
 * passes &gConfirmHintText into Text_Draw (shared text-draw primitive,
 * same one used by Duel_RunSelectScene for the sibling strings in this wave).
 * relocs.txt: 937 from:0x0200aae0 kind:load to:0x020c44c4.
 * Shift-JIS byte array, not a string literal -- project convention
 * (gOv004_FriendCodeFormat.c).
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
char gConfirmHintText[12] = {
    0x53, 0x54, 0x41, 0x52, 0x54, 0x3a, 0x8c, 0x88, 0x92, 0xe8, 0x00, 0x00,
};
