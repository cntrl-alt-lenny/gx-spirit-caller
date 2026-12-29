#include "../../game/script_commands.h"

extern int gListPagePicturePaletteReturn;

u32 gListPagePicturePaletteTransition[21] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x20, 0, gListPagePicturePaletteTransition[12]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 33, 0x20, 0, gListPagePicturePaletteReturn),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, -11, 30),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x20),
    SC_JUMP(gListPagePicturePaletteReturn),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 33, 0x20, 0, gListPagePicturePaletteReturn),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, 0, 0),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 33, 0xffdf),
    SC_JUMP(gListPagePicturePaletteReturn),
};
