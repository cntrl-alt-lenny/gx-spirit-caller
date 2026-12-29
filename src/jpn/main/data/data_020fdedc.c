#include "../../game/script_commands.h"

extern u32 gPackPageListSpriteRetry[];
extern int gPackPageListSpriteReturn;
extern u32 gPackPageListCellPlayback[];
extern u32 gPackPageListSpriteOrder[];
#include "../../game/script_fragments.h"
extern u32 gPackPageListPaletteUpdate[];

u32 data_020fdedc[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gPackPageListSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, data_020fdedc[10]),
    SC_CALL(gPackPageListCellPlayback),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fdedc[17]),
    SC_CALL(gPackPageListSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fdedc[24]),
    SC_CALL(gPackPageListSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, gPackPageListSpriteRetry),
    SC_CALL(gPackPageListPaletteUpdate),
};
