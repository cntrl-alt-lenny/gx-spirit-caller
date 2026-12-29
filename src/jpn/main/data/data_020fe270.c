#include "../../game/script_commands.h"

extern ScriptSpriteData gTrunkSprites[];

u32 data_020fe270[4] = {
    SC_SPRITE(OPERAND_VALUE, 46, gTrunkSprites),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_RETURN,
};
