#include "game/script_assets.h"
#include "game/script_commands.h"

extern int data_020d43f4;
extern unsigned char data_020d43f8[];

u32 data_020d43b8[] = {
    SC_CALL(data_020d43f8),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 5, 0, data_020d43f4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, data_020d43f4),
    SC_WAIT(OPERAND_NUMBER, 4),
    SC_SET_MESH(OPERAND_NUMBER, 13, data_020cdd30.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 63),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
};
