#include "../../game/script_commands.h"

extern unsigned char gListPagePicturePaletteOffset0[];

u32 gListPagePicturePaletteOffset[7] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, gListPagePicturePaletteOffset0),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 512),
    SC_RETURN,
};
