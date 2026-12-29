#include "../../game/script_commands.h"

extern int gEffectE0002PositionReturnCommands;

u32 gEffectE0002PositionCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 2, 8, 0, gEffectE0002PositionReturnCommands),
    SC_COPY(51, 36),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 0, 50, 51, 52),
};
