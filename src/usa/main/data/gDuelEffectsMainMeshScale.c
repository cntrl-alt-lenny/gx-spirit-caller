#include "../../game/script_commands.h"

extern int gDuelEffectsMainMeshScale_Return;

u32 gDuelEffectsMainMeshScale[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 4, 0, gDuelEffectsMainMeshScale[8]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 2, 0, gDuelEffectsMainMeshScale[8]),
    SC_JUMP(gDuelEffectsMainMeshScale_Return),

    /* data_020e43c4 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 8, 0, gDuelEffectsMainMeshScale[21]),
    SC_COPY(42, 23),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 42, -6),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 42, 208),
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
    SC_JUMP(gDuelEffectsMainMeshScale_Return),

    /* data_020e43f8 */
    SC_SET(42, 256),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 64, 0, gDuelEffectsMainMeshScale[26]),
    SC_SET(42, 160),

    /* data_020e440c */
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
    SC_JUMP(gDuelEffectsMainMeshScale_Return),
};
