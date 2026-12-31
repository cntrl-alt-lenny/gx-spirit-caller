#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

/* Execution continues here after the final SC_COPY in gEffectE0029HonooSetupCommands. */
u32 gEffectE0029HonooFinishCommands[11] = {
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, -9),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 44, 180),
    SC_WAIT(OPERAND_VALUE, 44),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 60, 12, 12, 12),
    SC_WAIT(OPERAND_NUMBER, 30),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
