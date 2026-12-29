#include "game/script_commands.h"

extern int gListPageSpriteReturn;
extern u32 gListPageSpriteFrame[];
extern u32 gListPageSpriteOrder[];
extern unsigned char gListPageSpritePosition[];
extern u32 gListPageSpritePaletteOffset[];

u32 gListPageSpriteUpdateLoop[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gListPageSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, gListPageSpriteUpdateLoop[10]),
    SC_CALL(gListPageSpriteFrame),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, gListPageSpriteUpdateLoop[17]),
    SC_CALL(gListPageSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, gListPageSpriteUpdateLoop[24]),
    SC_CALL(gListPageSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_CALL(gListPageSpritePaletteOffset),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gListPageSpriteUpdateLoop),
};
