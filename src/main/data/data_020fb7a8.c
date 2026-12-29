#include "game/script_commands.h"

extern u32 gRecipeFrameSpriteWait[];
extern int gRecipeFrameSpriteReturn;
extern u32 gRecipeFrameSpriteFrame[];
extern u32 gRecipeFrameSpriteOrder[];
extern unsigned char gRecipeFrameSpritePosition[];

u32 data_020fb7a8[24] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gRecipeFrameSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020fb7a8[10]),
    SC_CALL(gRecipeFrameSpriteFrame),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fb7a8[17]),
    SC_CALL(gRecipeFrameSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, gRecipeFrameSpriteWait),
    SC_CALL(gRecipeFrameSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),
};
