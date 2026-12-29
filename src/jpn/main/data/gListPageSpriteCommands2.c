#include "../../game/script_commands.h"

extern int gListPageSpriteHide;
extern ScriptSpriteData gTrunkSprites[];

u32 gListPageSpriteCommands2[5] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 2, gTrunkSprites),
    SC_JUMP(gListPageSpriteHide),
};
