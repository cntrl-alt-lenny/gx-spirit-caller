#include "game/script_commands.h"

extern unsigned char data_020fb638[];
extern u32 data_020fb64c[];
extern u32 data_020fb674[];

u32 data_020fb5f0[9] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x10, 0, data_020fb674),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, -16, -16, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
};

u32 data_020fb614[9] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x1, 0, data_020fb638),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x10, 0, data_020fb64c),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fb614),
};
