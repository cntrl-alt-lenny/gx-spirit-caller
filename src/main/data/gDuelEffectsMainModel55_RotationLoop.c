#include "game/script_commands.h"

extern u32 gDuelEffectsMainModelVisibilityCommands[];
extern unsigned char gDuelEffectsMainModel55_Rotate[];

u32 gDuelEffectsMainModel55_RotationLoop[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gDuelEffectsMainModel55_RotationLoop[11]),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_SUBTRACT, 49, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 49, 0, 0, gDuelEffectsMainModel55_RotationLoop),
    SC_JUMP(gDuelEffectsMainModel55_Rotate),

    /* data_020e2948 */
    SC_CALL(gDuelEffectsMainModelVisibilityCommands),
    SC_JUMP(gDuelEffectsMainModel55_Rotate),
};
