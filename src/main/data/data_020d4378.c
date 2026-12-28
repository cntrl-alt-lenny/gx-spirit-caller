#include "game/script_assets.h"
#include "game/script_commands.h"

extern int data_020d43b4;
extern unsigned char data_020d43f8[];

u32 data_020d4378[] = {
    SC_CALL(data_020d43f8),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 4, 0, data_020d43b4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, data_020d43b4),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_SET_MESH(OPERAND_NUMBER, 12, data_020cdd30.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 62),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
};
