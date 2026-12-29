#include "../../game/script_commands.h"

extern unsigned char gDuelEffectsMainScaleAndShow_Hide[];

u32 gDuelEffectsMainScaleAndShow[] = {
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 50, 51, 52),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LE, 48, 1, 0, gDuelEffectsMainScaleAndShow_Hide),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_RETURN,
};
