#include "game/script_commands.h"

extern int data_020f8ff0;
extern u32 data_020f9020[];

u32 data_020f8fc8[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_BG_LAYER(OPERAND_NUMBER, 4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x800, 0, data_020f8ff0),
    SC_CALL(data_020f9020),
    SC_JUMP(data_020f8ff0),
};
