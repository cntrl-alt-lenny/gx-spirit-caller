#include "game/script_commands.h"

extern unsigned char data_020d05cc[];
extern u32 data_020d0d00[];
extern ScriptModelData data_020dcfc0[];

u32 data_020d055c[] = {
    SC_SET(48, 0),
    SC_CALL(data_020d0d00),
    SC_SET(46, 30),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, data_020d055c[8]),
    SC_SET(46, 32),

    /* data_020d057c */
    SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 12),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, data_020d05cc),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 75),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
