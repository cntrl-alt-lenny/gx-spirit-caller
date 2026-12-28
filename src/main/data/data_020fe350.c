#include "game/script_commands.h"

extern ScriptSpriteData data_020faca0[];

u32 data_020fe350[4] = {
    SC_SPRITE(OPERAND_VALUE, 46, data_020faca0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_RETURN,
};
