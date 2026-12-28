#include "game/script_assets.h"
#include "game/script_commands.h"

extern int data_020e1de8;
extern u32 data_020e1dec[];
extern u32 data_020e1e08[];

u32 gDuelEffectsMainModel51Commands[] = {
    SC_ID_RANGES(OPERAND_NUMBER, 56, 0, 8),
    SC_CALL(data_020e1e08),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 46, 0, 0, data_020e1de8),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020ce1c0.entries),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 9, 9, 9),
    SC_FADE(OPERAND_VALUE, SC_BLOCK, 0, 43, 0, 0),
    SC_DEPTH_UPDATE(OPERAND_NUMBER, 1),
    SC_ID(OPERAND_NUMBER, 2, 2),
    SC_MOVE_TEXTURE(OPERAND_NUMBER, 0, 0, 0x0),

    /* data_020e1dd0 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, data_020e1dec),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel51Commands[22]),
};
