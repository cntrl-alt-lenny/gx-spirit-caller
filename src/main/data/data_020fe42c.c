#include "game/script_commands.h"

extern unsigned char data_020fe448[];

u32 data_020fe42c[7] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, data_020fe448),
    SC_SPRITE_OFFSETS(0, 512),
    SC_RETURN,
};
