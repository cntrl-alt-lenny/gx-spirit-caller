#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern ScriptModelData gDuelModelData[];
extern int gDuelEffectsMainModel56_Stop;
extern u32 gDuelEffectsMainModel56_SharedRotate7200[];
extern u32 gDuelEffectsMainModel56_SharedRotate14400[];

u32 gDuelEffectsMainModel56Commands[] = {
    SC_CALL(gDuelEffectsMainModel56_Select),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 46, 0, 0, gDuelEffectsMainModel56_Stop),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 0, 0, gDuelEffectsMainModel56Commands[163]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 1, 0, gDuelEffectsMainModel56Commands[163]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 2, 0, gDuelEffectsMainModel56Commands[163]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 3, 0, gDuelEffectsMainModel56Commands[163]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 4, 0, gDuelEffectsMainModel56Commands[163]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 10, 0, gDuelEffectsMainModel56Commands[170]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 11, 0, gDuelEffectsMainModel56Commands[177]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 13, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 15, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 17, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 20, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 23, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 26, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 28, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 30, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 32, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 34, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 36, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 38, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 41, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 43, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 45, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 47, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 49, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 51, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 53, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 55, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 57, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 59, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 61, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 63, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 65, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 67, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 69, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 73, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 76, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 79, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 81, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 83, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 85, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 87, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 89, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 91, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 93, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 95, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 97, 0, gDuelEffectsMainModel56_SharedRotate7200),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 100, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 102, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 104, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 107, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 109, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 111, 0, gDuelEffectsMainModel56_SharedRotate14400),
    SC_JUMP(gDuelEffectsMainModel56Commands[185]),

    /* data_020e2ca4 */
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gDuelModelData),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 320, 320, 320),
    SC_JUMP(gDuelEffectsMainModel56Commands[195]),

    /* data_020e2cc0 */
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gDuelModelData),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 18, 18, 18),
    SC_JUMP(gDuelEffectsMainModel56Commands[195]),

    /* data_020e2cdc */
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gDuelModelData),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 20, 20, 20),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel56Commands[195]),

    /* data_020e2cfc */
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gDuelModelData),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 8, 0, 0),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 20, 20, 20),
    SC_JUMP(gDuelEffectsMainModel56Commands[195]),

    /* data_020e2d24 */
    SC_ID(OPERAND_NUMBER, 2, 0),
};
