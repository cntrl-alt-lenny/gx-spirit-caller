#include "game/script_commands.h"

extern u32 data_020f9080[];
extern u32 data_020f908c[];
extern u32 data_020f9098[];
extern u32 data_020f90a4[];
extern u32 data_020f90b0[];
extern u32 data_020f90bc[];

u32 data_020f9020[24] = {
    SC_UNLOAD_BACKGROUND,
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 0, 0, data_020f9080),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 1, 0, data_020f908c),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, data_020f9098),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 3, 0, data_020f9080),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 4, 0, data_020f90a4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 5, 0, data_020f90b0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 6, 0, data_020f90bc),
    SC_JUMP(data_020f90a4),
};
