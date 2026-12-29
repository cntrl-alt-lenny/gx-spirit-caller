#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern u32 gDuelEffectsMainModel61To64_State2[];
extern u32 gDuelEffectsMainModel61To64_State20[];
extern u32 gDuelEffectsMainScaleAndShow[];

u32 gDuelEffectsMainModel61To64_Scale[] = {
    SC_SET(50, 11),
    SC_SET(51, 10),
    SC_SET(52, 10),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gDuelEffectsMainModel61To64_State2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 20, 0, gDuelEffectsMainModel61To64_State20),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gDuelEffectsMainModel61To64_Scale[23]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, gDuelEffectsMainModel61To64_Scale[32]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gDuelEffectsMainModel61To64_Scale[41]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 3, 0, gDuelEffectsMainModel61To64_Scale[50]),
    SC_JUMP(gDuelEffectsMainModel61To64_Scale[23]),

    /* data_020e35f0 */
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 51, 11),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 51, 40),
    SC_COPY(48, 11),
    SC_CALL(gDuelEffectsMainScaleAndShow),
    SC_JUMP(gDuelEffectsMainModel61To64_Wait),

    /* data_020e3614 */
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 51, 13),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 51, 40),
    SC_COPY(48, 13),
    SC_CALL(gDuelEffectsMainScaleAndShow),
    SC_JUMP(gDuelEffectsMainModel61To64_Wait),

    /* data_020e3638 */
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 51, 15),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 51, 40),
    SC_COPY(48, 15),
    SC_CALL(gDuelEffectsMainScaleAndShow),
    SC_JUMP(gDuelEffectsMainModel61To64_Wait),

    /* data_020e365c */
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 51, 17),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 51, 40),
    SC_COPY(48, 17),
    SC_CALL(gDuelEffectsMainScaleAndShow),
    SC_JUMP(gDuelEffectsMainModel61To64_Wait),
};
