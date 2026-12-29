#include "game/script_commands.h"

extern unsigned char gPopupSpriteResetOffsets[];

u32 gPopupSpriteOffsets[7] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, gPopupSpriteResetOffsets),
    SC_SPRITE_OFFSETS(0, 512),
    SC_RETURN,
};
