#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gPackPageFrameBookLoop[34] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 0x40, 0, gPackPageFrameBookLoop[17]),
    SC_ANIMATION_MODES(OPERAND_VALUE, 0, 45, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 45, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 40, 0, gPackPageFrameBookLoop[28]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 370, 0, gPackPageFrameBookLoop),
    SC_SET(45, 70),
    SC_JUMP(gPackPageFrameBookLoop),

    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_MOVE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 4, 0),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x40),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_JUMP(gPackPageFrameBookReset),

    SC_MOVE(OPERAND_NUMBER, SC_ASYNC, 30, 54, 4, 0),
    SC_JUMP(gPackPageFrameBookLoop),
    0, /* Unexplained trailing word. */
};
