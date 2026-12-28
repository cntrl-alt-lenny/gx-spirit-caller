#include "../../game/script_commands.h"

extern ScriptSpriteData data_020fabc0[];
extern u32 data_020fbcc0[];

u32 gOv006_DialogSpriteCommands0[7] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 26, data_020fabc0),
    SC_SPRITE_FRAME(OPERAND_NUMBER, 0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(data_020fbcc0),
};

u32 gOv006_DialogSpriteCommands1[7] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 27, data_020fabc0),
    SC_SPRITE_FRAME(OPERAND_NUMBER, 0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(data_020fbcc0),
};
