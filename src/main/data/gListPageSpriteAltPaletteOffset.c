#include "game/script_commands.h"

extern unsigned char gListPageSpritePaletteOffset1024[];

u32 gListPageSpriteAltPaletteOffset[7] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, gListPageSpritePaletteOffset1024),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 1536),
    SC_RETURN,
};
