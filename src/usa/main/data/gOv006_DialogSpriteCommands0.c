#include "../../game/script_commands.h"

extern ScriptSpriteData gTrunkSprites[];
extern u32 gOv006_DialogSpriteVisibilityLoop[];

u32 gOv006_DialogSpriteCommands0[7] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 26, gTrunkSprites),
    SC_SPRITE_FRAME(OPERAND_NUMBER, 0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gOv006_DialogSpriteVisibilityLoop),
};

u32 gOv006_DialogSpriteCommands1[7] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 27, gTrunkSprites),
    SC_SPRITE_FRAME(OPERAND_NUMBER, 0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gOv006_DialogSpriteVisibilityLoop),
};
