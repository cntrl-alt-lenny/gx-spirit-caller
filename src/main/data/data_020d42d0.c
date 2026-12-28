#include "game/script_assets.h"
#include "game/script_commands.h"

extern int data_020d4320;
extern unsigned char data_020d43f8[];

u32 data_020d42d0[] = {
    SC_CALL(data_020d43f8),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 2, 0, data_020d4320),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_SET_MESH(OPERAND_NUMBER, 9, data_020cdd30.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 60),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, data_020d4320),
    SC_WAIT(OPERAND_NUMBER, 81),

    /* data_020d4310 */
    SC_FILE_PATH(OPERAND_NUMBER, 60),
    SC_WAIT(OPERAND_NUMBER, 60),
    SC_JUMP(data_020d42d0[16]),
};
