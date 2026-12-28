#include "game/script_commands.h"

extern unsigned char data_020fa050[];
extern u32 data_020fa060[];

u32 data_020fa028[10] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x10, 0, data_020fa060),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, data_020fa050),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 512),
    SC_RETURN,
};
