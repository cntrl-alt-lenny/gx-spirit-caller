#include "../../game/script_commands.h"

extern u32 gOv006_DialogSpriteWait[];
extern int gOv006_DialogSpriteReturn;
extern u32 gOv006_DialogSpriteFrame[];
extern u32 gOv006_DialogSpriteOrder[];
#include "../../game/script_fragments.h"

u32 data_020fbce4[24] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gOv006_DialogSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020fbce4[10]),
    SC_CALL(gOv006_DialogSpriteFrame),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fbce4[17]),
    SC_CALL(gOv006_DialogSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, gOv006_DialogSpriteWait),
    SC_CALL(gOv006_DialogSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),
};
