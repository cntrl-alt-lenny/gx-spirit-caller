#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern u32 gEffectE1109MaterialCommands[];

u32 gEffectE1109FrameLoop[] = {
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, gEffectE1109Unload),
    SC_COPY(48, 49),
    SC_CALCULATE(OPERAND_NUMBER, SC_REMAINDER, 48, 60),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, gEffectE1109FrameLoop[17]),
    SC_COPY(48, 49),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 60),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 48, 2, 0, gEffectE1109FrameLoop[17]),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 60, 0),

    /* data_020d3fe4 */
    SC_COPY(48, 49),
    SC_CALCULATE(OPERAND_VALUE, SC_SUBTRACT, 48, 44),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, -20, 0, gEffectE1109FrameLoop[30]),
    SC_COPY(43, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 43, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_REMAINDER, 43, 3),
    SC_CALL(gEffectE1109MaterialCommands),

    /* data_020d4018 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, -40, 0, gEffectE1109FrameLoop[40]),
    SC_COPY(43, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 43, 0),
    SC_CALCULATE(OPERAND_NUMBER, SC_REMAINDER, 43, 3),
    SC_CALL(gEffectE1109MaterialCommands),

    /* data_020d4040 */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP(gEffectE1109FrameLoop),
};
