#include "../../game/script_commands.h"

extern unsigned char data_020fb558[];
extern u32 data_020fb56c[];
extern u32 data_020fb594[];

u32 data_020fb510[9] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x10, 0, data_020fb594),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, -16, -16, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
};

u32 data_020fb534[9] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x1, 0, data_020fb558),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x10, 0, data_020fb56c),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fb534),
};
