#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char data_020cff9c[];
extern u32 data_020d0344[];

u32 data_020cfee8[] = {
    SC_WAIT(OPERAND_NUMBER, 15),
    SC_CALL(data_020d0344),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 45, -1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 48, 4, 0, data_020cfee8[10]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 45, 2),

    /* data_020cff10 */
    SC_SET(46, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GE, 45, 10, 0, data_020cfee8[15]),
    SC_SET(46, 0),

    /* data_020cff24 */
    SC_CALCULATE(OPERAND_NUMBER, SC_REMAINDER, 45, 10),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, data_020d6a00.entries, 0x400, 0x0),
    SC_FILE_LIST(OPERAND_VALUE, 45, data_020cfce0),
    SC_SET_VERTICES(OPERAND_VALUE, 46, data_020d6a00.entries),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 48, 1, 0, data_020cfee8[39]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, 32),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 64),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_JUMP(data_020cff9c),

    /* data_020cff84 */
    SC_SET_POSITION(OPERAND_NUMBER, 33, 177, 228),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_JUMP(data_020cff9c),
};
