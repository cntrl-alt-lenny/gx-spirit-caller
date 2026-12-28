#include "../../game/script_commands.h"

extern ScriptSpriteData data_020fabc0[];

u32 data_020fe270[4] = {
    SC_SPRITE(OPERAND_VALUE, 46, data_020fabc0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_RETURN,
};
