#include "../../game/script_commands.h"

extern ScriptModelData gDuelModelData[];

u32 gDuelEffectsMainModel56_SharedRotate14400[] = {
    SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, gDuelModelData, -1, 53),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_ID(OPERAND_NUMBER, 2, 0),

    /* data_020e2db0 */
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 14400, 0, 256, 0),
    SC_JUMP(gDuelEffectsMainModel56_SharedRotate14400[12]),
};
