#include "../../game/script_commands.h"

extern int gPackPageListCellPlaybackReturn;

u32 gPackPageListCellPlayback[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 44, 0, 0, gPackPageListCellPlayback[12]),
    SC_ANIMATION_MASK(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_ANIMATION_MASK(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_CELL_PLAYBACK(OPERAND_NUMBER, OPERAND_VALUE, 2, 0, 0, 45),
    SC_JUMP(gPackPageListCellPlaybackReturn),

    SC_ANIMATION_MASK(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_ANIMATION_MASK(OPERAND_VALUE, OPERAND_NUMBER, 44, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x2, 0, gPackPageListCellPlayback[24]),
    SC_CELL_PLAYBACK(OPERAND_VALUE, OPERAND_VALUE, 2, 0, 44, 45),
    SC_JUMP(gPackPageListCellPlaybackReturn),

    SC_CELL_PLAYBACK(OPERAND_VALUE, OPERAND_VALUE, 0, 0, 44, 45),
    SC_JUMP(gPackPageListCellPlaybackReturn),
};
