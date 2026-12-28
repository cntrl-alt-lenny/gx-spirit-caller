#include "game/script_commands.h"

extern int data_020d46b0;
extern u32 data_020d46b4[];
extern ScriptModelData data_020dcfc0[];

u32 data_020d4658[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 1, 0, data_020d46b4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 4, 0, data_020d46b0),
    SC_LOAD_MODEL(OPERAND_NUMBER, 123, data_020dcfc0),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 2, 0, data_020d4658[20]),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),

    /* data_020d46a8 */
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_UNLOAD_MODEL,
};
