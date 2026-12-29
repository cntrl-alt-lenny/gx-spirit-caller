#include "../../game/script_commands.h"

extern int gStaffRollPairGameExitReturnCommands;
extern u32 gStaffRollPairGamePositionCommands[];
extern u32 gStaffRollPairGameRotationCommands[];
extern unsigned char gStaffRollPairGameAlphaCommands[];
extern u32 gStaffRollPairGameExitCommands[];

u32 gStaffRollPairGameUpdateLoopCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 8, 0, gStaffRollPairGameUpdateLoopCommands[9]),
    SC_CALL(gStaffRollPairGameExitCommands),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -9),
    SC_JUMP(gStaffRollPairGameExitReturnCommands),

    /* data_020c7674 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 16, 0, gStaffRollPairGameUpdateLoopCommands[16]),
    SC_CALL(gStaffRollPairGamePositionCommands),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -17),

    /* data_020c7690 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 128, 0, gStaffRollPairGameUpdateLoopCommands[23]),
    SC_CALL(gStaffRollPairGameRotationCommands),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -129),

    /* data_020c76ac */
    SC_CALL(gStaffRollPairGameAlphaCommands),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gStaffRollPairGameUpdateLoopCommands),
};
