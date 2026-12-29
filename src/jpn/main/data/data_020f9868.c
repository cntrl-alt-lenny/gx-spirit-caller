#include "../../game/script_commands.h"

extern u32 gListPagePictureWait[];
extern int gListPagePictureReturn;
extern u32 gListPagePictureFilePath[];
extern u32 gListPagePictureOrder[];
extern unsigned char gListPagePicturePosition[];
extern u32 gListPagePictureFrame[];
extern u32 gListPagePicturePaletteOffset[];
extern u32 gListPagePicturePaletteTransition[];

u32 data_020f9868[43] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gListPagePictureReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x200, 0, data_020f9868[12]),
    SC_CALL(gListPagePictureFilePath),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x200),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020f9868[19]),
    SC_CALL(gListPagePictureOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020f9868[26]),
    SC_CALL(gListPagePicturePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020f9868[33]),
    SC_CALL(gListPagePictureFrame),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x8, 0, data_020f9868[38]),
    SC_CALL(gListPagePicturePaletteOffset),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, gListPagePictureWait),
    SC_CALL(gListPagePicturePaletteTransition),
};
