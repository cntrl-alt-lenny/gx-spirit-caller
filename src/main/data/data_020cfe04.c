#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char data_020cfeac[];
extern u32 data_020d0344[];

u32 data_020cfe04[] = {
    SC_WAIT(OPERAND_NUMBER, 15),
    SC_CALL(data_020d0344),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 45, -1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 48, 4, 0, data_020cfe04[10]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 45, 2),

    /* data_020cfe2c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_GE, 45, 10, 0, data_020cfe04[14]),
    SC_STOP,

    /* data_020cfe3c */
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 45, 10),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, data_020d6a00.entries, 0x0, 0x0),
    SC_FILE_LIST(OPERAND_VALUE, 45, data_020cfce0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 48, 1, 0, data_020cfe04[36]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, 29),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 64),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_JUMP(data_020cfeac),

    /* data_020cfe94 */
    SC_SET_POSITION(OPERAND_NUMBER, 30, 177, 228),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_JUMP(data_020cfeac),
};
