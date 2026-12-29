#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gPackOpeningModelCommands1[36] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 0, 0, gPackOpeningModelCommands1[10]),
    SC_SET(46, 1),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 46, 2),
    SC_CALL(gPackOpeningModelCommands1[14]),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 0x2),
    SC_JUMP(gPackOpeningModelCommands1),

    SC_SET(50, 300),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 2, 1, 0, gPackOpeningModelCommands1[19]),
    SC_SET(50, 300),

    SC_WAIT(OPERAND_VALUE, 50),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gPackModels.entries),
    SC_SET_POSITION(OPERAND_NUMBER, 12, 125, 232),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 15, 15, 15),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_VALUE, 50),
    SC_UNLOAD_MODEL,
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_RETURN,
    0, /* Unexplained trailing word. */
};
