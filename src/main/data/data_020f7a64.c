#include "game/script_commands.h"

extern unsigned char data_020f7a84[];
extern u32 data_020f7a98[];

u32 data_020f7a64[8] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x8000, 0, data_020f7a84),
    SC_CALL(data_020f7a98),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020f7a64),
};
