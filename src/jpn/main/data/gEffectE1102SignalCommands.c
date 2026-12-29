#include "../../game/effect_scripts.h"
#include "../../game/script_commands.h"

u32 gEffectE1102SignalCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE1102SignalCommands[9]),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 20, -2),
    SC_JUMP(gEffectE1102SignalStop),

    /* data_020d335c */
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 20, -3),
    SC_JUMP(gEffectE1102SignalStop),
};
