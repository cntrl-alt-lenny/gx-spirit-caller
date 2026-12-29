#include "../../game/script_commands.h"

extern unsigned char gDuelEffectsMainMeshRotateToZero[];

u32 gDuelEffectsMainMeshRotate[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 16, 0, gDuelEffectsMainMeshRotate[7]),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    SC_RETURN,

    /* data_020e42a8 */
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_RETURN,
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 16, 0, gDuelEffectsMainMeshRotateToZero),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 12, 0, 64, 0),
    SC_RETURN,
};
