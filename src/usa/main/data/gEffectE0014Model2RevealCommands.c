#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0014Model2RevealCommands[20] = {
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 20),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_COPY(38, 35),
    SC_COPY(39, 36),
    SC_COPY(40, 37),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 39, 5),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
    SC_COPY(39, 36),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 39, 37),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 30, 38, 39, 40),
    SC_WAIT(OPERAND_NUMBER, 40),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
