#include "../../game/duel_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gDuelEffectsMainModel55_Rotate[7] = {
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 1200, 0, -256, 0),
    SC_SET(49, 1200),
};

/* Execution falls through to this loop. */
u32 gDuelEffectsMainModel55_RotationLoop[15] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gDuelEffectsMainModel55_RotationLoop[11]),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_SUBTRACT, 49, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 49, 0, 0, gDuelEffectsMainModel55_RotationLoop),
    SC_JUMP(gDuelEffectsMainModel55_Rotate),

    /* data_020e2868 */
    SC_CALL(gDuelEffectsMainModelVisibilityCommands),
    SC_JUMP(gDuelEffectsMainModel55_Rotate),
};
