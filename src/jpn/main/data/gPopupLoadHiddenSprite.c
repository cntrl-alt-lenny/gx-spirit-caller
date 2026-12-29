#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gPopupLoadHiddenSprite[4] = {
    SC_SPRITE(OPERAND_VALUE, 46, gTrunkSprites),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_RETURN,
};
