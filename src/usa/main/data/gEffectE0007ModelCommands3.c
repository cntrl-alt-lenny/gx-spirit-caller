#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern ScriptModelData gEffectModelData[];

u32 gEffectE0007ModelCommands3[] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 17, gEffectModelData),
    SC_SET_POSITION(OPERAND_NUMBER, 0, 148, 224),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 25),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 80),
    SC_COPY(48, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 4096),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 48, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 48, 1, 0, gEffectE0007ModelCommands3[31]),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 128, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 20),
    SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 30, 167, 0, 0),
    SC_JUMP(gEffectE0007Model3FinishCommands),

    /* data_020cf2b8 */
    SC_WAIT(OPERAND_NUMBER, 20),
    SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 30, 39, 0, 0),
    SC_JUMP(gEffectE0007Model3FinishCommands),
};
