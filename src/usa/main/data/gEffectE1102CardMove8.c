#include "../../game/script_commands.h"

extern int gEffectE1102CardMoveReturn;

u32 gEffectE1102CardMove8[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 2, 8, 0, gEffectE1102CardMoveReturn),
    SC_COPY(51, 36),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 0, 50, 51, 52),
};
