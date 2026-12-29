#include "game/script_commands.h"

extern unsigned char gListPageSpritePaletteOffset0[];
extern u32 gListPageSpriteAltPaletteOffset[];

u32 gListPageSpritePaletteOffset[10] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x10, 0, gListPageSpriteAltPaletteOffset),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, gListPageSpritePaletteOffset0),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 512),
    SC_RETURN,
};
