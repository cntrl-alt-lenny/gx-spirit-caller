#include "../../game/list_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gListPagePictureUpdate[43] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gListPagePictureReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x200, 0, gListPagePictureUpdate[12]),
    SC_CALL(gListPagePictureFilePath),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x200),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, gListPagePictureUpdate[19]),
    SC_CALL(gListPagePictureOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, gListPagePictureUpdate[26]),
    SC_CALL(gListPagePicturePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, gListPagePictureUpdate[33]),
    SC_CALL(gListPagePictureFrame),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x8, 0, gListPagePictureUpdate[38]),
    SC_CALL(gListPagePicturePaletteOffset),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, gListPagePictureWait),
    SC_CALL(gListPagePicturePaletteTransition),
};
