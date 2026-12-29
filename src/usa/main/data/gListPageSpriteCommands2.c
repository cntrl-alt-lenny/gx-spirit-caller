#include "../../game/list_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gListPageSpriteCommands2[5] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 2, gTrunkSprites),
    SC_JUMP(gListPageSpriteHide),
};
