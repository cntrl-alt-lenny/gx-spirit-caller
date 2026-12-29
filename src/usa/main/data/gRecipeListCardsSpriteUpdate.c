#include "../../game/list_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gRecipeListCardsSpriteUpdate[28] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gRecipeListCardsSpriteReturn0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x200, 0, gRecipeListCardsSpriteUpdate[14]),
    SC_CALL(gRecipeListCardsSpriteFilePath),
    SC_CALL(gRecipeListCardsSpritePaletteOffset),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x200),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, gRecipeListCardsSpriteUpdate[21]),
    SC_CALL(gRecipeListCardsSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, gRecipeListCardsSpriteWait),
    SC_CALL(gRecipeListCardsSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),
};
