#include "../../game/script_commands.h"

extern u32 gPopupSpriteRetry[];
extern int gPopupSpriteReturn;
extern u32 gPopupSpriteFrame[];
extern u32 gPopupSpriteOrder[];
#include "../../game/script_fragments.h"
extern u32 gPopupSpriteOffsets[];

u32 data_020fe2a4[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gPopupSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020fe2a4[10]),
    SC_CALL(gPopupSpriteFrame),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fe2a4[17]),
    SC_CALL(gPopupSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fe2a4[24]),
    SC_CALL(gPopupSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x8, 0, gPopupSpriteRetry),
    SC_CALL(gPopupSpriteOffsets),
};
