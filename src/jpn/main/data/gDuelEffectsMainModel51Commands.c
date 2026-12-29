#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern int gDuelEffectsMainModel51_Stop;
extern u32 gDuelEffectsMainModel51_Unload[];
extern u32 gDuelEffectsMainModel51_Select[];

u32 gDuelEffectsMainModel51Commands[] = {
    SC_ID_RANGES(OPERAND_NUMBER, 56, 0, 8),
    SC_CALL(gDuelEffectsMainModel51_Select),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 46, 0, 0, gDuelEffectsMainModel51_Stop),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gDuelFieldAndCardModels.entries),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 9, 9, 9),
    SC_FADE(OPERAND_VALUE, SC_BLOCK, 0, 43, 0, 0),
    SC_DEPTH_UPDATE(OPERAND_NUMBER, 1),
    SC_ID(OPERAND_NUMBER, 2, 2),
    SC_MOVE_TEXTURE(OPERAND_NUMBER, 0, 0, 0x0),

    /* data_020e1cf0 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gDuelEffectsMainModel51_Unload),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel51Commands[22]),
};
