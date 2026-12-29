#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern ScriptModelData gDuelModelData[];
extern u32 gDuelEffectsMainModel54_WaitState2[];
extern int gDuelEffectsMainModel54And55_Stop;

u32 gDuelEffectsMainModel54Commands[] = {
    SC_SET(45, 0),
    SC_CALL(gDuelEffectsMainModel54And55_Select),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 46, 0, 0, gDuelEffectsMainModel54And55_Stop),
    SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, gDuelModelData, -1, 53),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_DEPTH_UPDATE(OPERAND_NUMBER, 1),
    SC_ID(OPERAND_NUMBER, 2, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 72, 0, gDuelEffectsMainModel54_WaitState2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 75, 0, gDuelEffectsMainModel54_WaitState2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 78, 0, gDuelEffectsMainModel54_WaitState2),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_FLAG5(OPERAND_NUMBER, 0),
    SC_FLAG6(OPERAND_NUMBER, 1),
};
