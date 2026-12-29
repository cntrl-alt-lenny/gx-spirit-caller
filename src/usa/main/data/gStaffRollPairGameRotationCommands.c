#include "../../game/script_commands.h"

extern unsigned char gStaffRollPairGameReverseRotationCommands[];

u32 gStaffRollPairGameRotationCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 2, 0, gStaffRollPairGameReverseRotationCommands),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 30, 0, 0, 0),
    SC_RETURN,
};
