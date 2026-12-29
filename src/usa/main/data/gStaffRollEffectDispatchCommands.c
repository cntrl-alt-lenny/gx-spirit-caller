#include "../../game/staff_roll_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gStaffRollEffectDispatchCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 1, 0, gStaffRollEndFadeCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 2, 0, gStaffRollEffectDispatchCommands[8]),
    SC_CALL(gStaffRollFadeInCommands),

    /* data_020c7860 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 4, 0, gStaffRollEffectLoopCommands),
    SC_CALL(gStaffRollFadeOutCommands),
};
