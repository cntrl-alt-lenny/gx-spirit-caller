#include "../../game/script_objects.h"

#pragma pool_strings on

/* ScriptBackgroundData and ScriptSpriteData have this layout. No script selects
 * these entries to tell which interpretation of the size and offset to use. */
typedef struct {
    const char *file;
    u8 colourMode, size;
    u16 pad06;
    int offset, paletteOffset;
    ScriptVec pos;
    u32 flags;
} PictureData;

char gPath_pc_jp0202b_10_LZ5bg[] = "/pc/jp0202b_10.LZ5bg";
static struct {
    char card[sizeof("/card24/0000.5bg")];
    char cursor[sizeof("/duel2d/cursor.LZ5bg")];
} paths = { "/card24/0000.5bg", "/duel2d/cursor.LZ5bg" };

__declspec(align(16)) PictureData data_020f7e30[] = {
    { gPath_pc_jp0202b_10_LZ5bg, 1, 0, 0, 0, 0, { 0, 0, 0 }, 1 },
    { paths.card, 1, 2, 0, 0, 0, { 0, 0, 0 }, 0 },
    { paths.cursor, 0, 2, 0, 0x11c00, 0, { 0, 0, 0 }, 0 },
};
