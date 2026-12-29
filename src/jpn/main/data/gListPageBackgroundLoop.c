#include "../../game/script_commands.h"

extern u32 gListPageSelectBackground[];

u32 gListPageBackgroundLoop[11] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, gListPageBackgroundLoop[7]),
    SC_CALL(gListPageSelectBackground),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gListPageBackgroundLoop),
    SC_RETURN,
};
