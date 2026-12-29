#include "../../game/ov004_core.h"

extern char gOv004_CellFileEnding[], gOv004_AnimationFileEnding[];
extern char gOv004_CharacterFileEnding[], gOv004_PaletteFileEnding[];

const SpriteEndingTable gOv004_SpriteFileEndings = {
    {
        gOv004_CellFileEnding, gOv004_AnimationFileEnding,
        gOv004_CharacterFileEnding, gOv004_PaletteFileEnding,
    },
    128,
};

const ConsolesCursorTable gOv004_ConsolesCursorFlips = {
    { { 0, 0x10000000, ATTR01_FLIP_Y, 0x10000000 | ATTR01_FLIP_Y } },
    1536, 128,
};
