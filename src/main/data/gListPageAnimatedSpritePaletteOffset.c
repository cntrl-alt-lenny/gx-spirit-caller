#include "game/script_commands.h"

extern unsigned char gListPageAnimatedSpritePaletteOffset0[];

u32 gListPageAnimatedSpritePaletteOffset[7] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, gListPageAnimatedSpritePaletteOffset0),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 512),
    SC_RETURN,
};
