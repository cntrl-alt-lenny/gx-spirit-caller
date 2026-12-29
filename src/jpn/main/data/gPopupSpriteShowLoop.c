#include "../../game/picture_scripts.h"
#include "../../game/script_commands.h"

u32 gPopupSpriteShowLoop[8] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(gPopupSpriteClearValue33),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gPopupSpriteShowLoop),
};
