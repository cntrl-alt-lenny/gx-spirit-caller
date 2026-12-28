#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char data_020d427c[];
extern u32 data_020d4290[];
extern unsigned char data_020d43f8[];

u32 data_020d4248[] = {
    SC_CALL(data_020d43f8),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, data_020d4290),
    SC_SET_MESH(OPERAND_NUMBER, 8, data_020cdd30.entries),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d427c),
    SC_FILE_PATH(OPERAND_NUMBER, 59),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 105),
};
