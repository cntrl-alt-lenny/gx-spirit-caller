#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern u32 gDuelEffectsMainModel57To60_State2[];
extern u32 gDuelEffectsMainModel57To60_State20[];
extern u32 gDuelEffectsMainScaleAndShow[];

u32 gDuelEffectsMainModel57To60_Scale[] = {
    SC_SET(50, 11),
    SC_SET(51, 10),
    SC_SET(52, 10),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gDuelEffectsMainModel57To60_State2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 20, 0, gDuelEffectsMainModel57To60_State20),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gDuelEffectsMainModel57To60_Scale[23]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, gDuelEffectsMainModel57To60_Scale[32]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gDuelEffectsMainModel57To60_Scale[41]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 3, 0, gDuelEffectsMainModel57To60_Scale[50]),
    SC_JUMP(gDuelEffectsMainModel57To60_Scale[23]),

    /* data_020e34dc */
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 51, 10),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 51, 40),
    SC_COPY(48, 10),
    SC_CALL(gDuelEffectsMainScaleAndShow),
    SC_JUMP(gDuelEffectsMainModel57To60_Wait),

    /* data_020e3500 */
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 51, 12),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 51, 40),
    SC_COPY(48, 12),
    SC_CALL(gDuelEffectsMainScaleAndShow),
    SC_JUMP(gDuelEffectsMainModel57To60_Wait),

    /* data_020e3524 */
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 51, 14),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 51, 40),
    SC_COPY(48, 14),
    SC_CALL(gDuelEffectsMainScaleAndShow),
    SC_JUMP(gDuelEffectsMainModel57To60_Wait),

    /* data_020e3548 */
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 51, 16),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 51, 40),
    SC_COPY(48, 16),
    SC_CALL(gDuelEffectsMainScaleAndShow),
    SC_JUMP(gDuelEffectsMainModel57To60_Wait),
};
