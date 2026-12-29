#include "../../game/list_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gListPageSpriteCommands1[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 1, gTrunkSprites),
    SC_CALL(gListPagePictureInit),
    SC_UNLOAD_SPRITE,
    SC_JUMP(gListPageSpriteCommands1),
};
