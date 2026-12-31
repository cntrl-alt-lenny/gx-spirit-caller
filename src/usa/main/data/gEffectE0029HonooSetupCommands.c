#include "../../game/script_assets.h"
#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

#include "../../game/script_fragments.h"

/* Continue at gEffectE0029HonooFinishCommands. The compiler puts the shorter part first in a shared file. */
u32 gEffectE0029HonooSetupCommands[31] = {
    SC_COPY(44, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 9),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 44, 30),
    SC_WAIT(OPERAND_VALUE, 44),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE0029HonooSetupCommands[14]),
    SC_LOAD_SHARED(OPERAND_NUMBER, 64, gEffectModelData, 1, -1),
    SC_JUMP(gEffectE0029HonooSetupCommands[18]),

    /* data_020d1e1c */
    SC_LOAD_MODEL(OPERAND_NUMBER, 64, gEffectModelData),
    SC_JUMP(gEffectE0029HonooSetupCommands[18]),

    /* data_020d1e2c */
    SC_SET(35, 0),
    SC_SET(36, 122),
    SC_SET(37, 136),
    SC_CALL(gEffectE0029HonooPositionCommands),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_COPY(44, 34),
};
