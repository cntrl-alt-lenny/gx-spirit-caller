#include "../../game/script_assets.h"
#include "../../game/list_scripts.h"
#include "../../game/script_commands.h"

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
