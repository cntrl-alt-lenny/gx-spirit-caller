#include "../../game/script_commands.h"

extern u32 gListPagePictureInit[];
extern ScriptSpriteData gTrunkSprites[];

u32 gListPageSpriteCommands4[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 4, gTrunkSprites),
    SC_CALL(gListPagePictureInit),
    SC_UNLOAD_SPRITE,
    SC_JUMP(gListPageSpriteCommands4),
};

u32 gListPageSpriteCommands3[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 3, gTrunkSprites),
    SC_CALL(gListPagePictureInit),
    SC_UNLOAD_SPRITE,
    SC_JUMP(gListPageSpriteCommands3),
};
