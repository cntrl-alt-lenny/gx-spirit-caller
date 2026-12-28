#include "game/script_commands.h"

extern unsigned char data_020fa07c[];

u32 data_020fa060[7] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, data_020fa07c),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 1536),
    SC_RETURN,
};
