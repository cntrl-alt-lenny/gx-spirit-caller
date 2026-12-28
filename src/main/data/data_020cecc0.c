#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char data_020cecf4[];

u32 data_020cecc0[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020cecc0[8]),
    SC_SET_MESH(OPERAND_NUMBER, 12, data_020cdd30.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 61),
    SC_JUMP(data_020cecf4),

    /* data_020cece0 */
    SC_SET_MESH(OPERAND_NUMBER, 13, data_020cdd30.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 62),
    SC_JUMP(data_020cecf4),
};
