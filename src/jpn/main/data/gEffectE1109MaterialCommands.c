#include "../../game/script_commands.h"

u32 gEffectE1109MaterialCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 43, 0, 0, gEffectE1109MaterialCommands[9]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 43, 1, 0, gEffectE1109MaterialCommands[12]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 43, 2, 0, gEffectE1109MaterialCommands[15]),

    /* data_020d4088 */
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 0),
    SC_RETURN,

    /* data_020d4094 */
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 1, 0),
    SC_RETURN,

    /* data_020d40a0 */
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 2, 0),
    SC_RETURN,
};
