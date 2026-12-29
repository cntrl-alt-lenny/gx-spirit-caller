#include "game/script_commands.h"

extern int gListPageAnimatedSpriteReturn;
extern u32 gListPageAnimatedSpritePlayback[];
extern u32 gListPageAnimatedSpriteOrder[];
extern unsigned char gListPageAnimatedSpritePosition[];
extern u32 gListPageAnimatedSpritePaletteOffset[];

u32 gListPageAnimatedSpriteUpdateLoop[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gListPageAnimatedSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, gListPageAnimatedSpriteUpdateLoop[10]),
    SC_CALL(gListPageAnimatedSpritePlayback),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, gListPageAnimatedSpriteUpdateLoop[17]),
    SC_CALL(gListPageAnimatedSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, gListPageAnimatedSpriteUpdateLoop[24]),
    SC_CALL(gListPageAnimatedSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_CALL(gListPageAnimatedSpritePaletteOffset),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gListPageAnimatedSpriteUpdateLoop),
};
