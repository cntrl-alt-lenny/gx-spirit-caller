#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern ScriptModelData gEffectModelData[];

u32 gAttackReflectionModelCommands[] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 37, gEffectModelData),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 41),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 14, 14, 4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gAttackReflectionFinishCommands),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 0),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 18, 18, 4),
    /* Falls through to gAttackReflectionFinishCommands. */
};
