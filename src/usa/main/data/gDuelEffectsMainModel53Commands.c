#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern ScriptModelData gDuelModelData[];
extern u32 gDuelEffectsMainModel53_Row103[];
extern u32 gDuelEffectsMainModel53_Row105[];
extern u32 gDuelEffectsMainModel53_Rows18_21_24[];
extern u32 gDuelEffectsMainModel53_Row98[];
extern u32 gDuelEffectsMainModel53_Rows39And70[];
extern int gDuelEffectsMainModel53_Stop;

u32 gDuelEffectsMainModel53Commands[] = {
    SC_CALL(gDuelEffectsMainModel53_Select),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 46, 0, 0, gDuelEffectsMainModel53_Stop),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gDuelModelData),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_DEPTH_UPDATE(OPERAND_NUMBER, 1),
    SC_ID(OPERAND_NUMBER, 2, 1),
    SC_MOVE_TEXTURE(OPERAND_NUMBER, 0, 0, 0x1000),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 12, 0, gDuelEffectsMainModel53Commands[66]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 14, 0, gDuelEffectsMainModel53Commands[66]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 16, 0, gDuelEffectsMainModel53Commands[66]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 18, 0, gDuelEffectsMainModel53_Rows18_21_24),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 21, 0, gDuelEffectsMainModel53_Rows18_21_24),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 24, 0, gDuelEffectsMainModel53_Rows18_21_24),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 27, 0, gDuelEffectsMainModel53Commands[102]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 29, 0, gDuelEffectsMainModel53Commands[102]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 31, 0, gDuelEffectsMainModel53Commands[102]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 39, 0, gDuelEffectsMainModel53_Rows39And70),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 70, 0, gDuelEffectsMainModel53_Rows39And70),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 98, 0, gDuelEffectsMainModel53_Row98),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 99, 0, gDuelEffectsMainModel53Commands[138]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 101, 0, gDuelEffectsMainModel53_Row101),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 103, 0, gDuelEffectsMainModel53_Row103),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 46, 105, 0, gDuelEffectsMainModel53_Row105),
    SC_JUMP(gDuelEffectsMainModel53_Wait),

    /* data_020e2150 */
    SC_FLAG9(OPERAND_NUMBER, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 7, 0, 0, gDuelEffectsMainModel53Commands[78]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 7, 1, 0, gDuelEffectsMainModel53Commands[86]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 7, 2, 0, gDuelEffectsMainModel53Commands[94]),
    SC_JUMP(gDuelEffectsMainModel53Commands[94]),

    /* data_020e2180 */
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 6, 0),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 29, 1),
    SC_JUMP(gDuelEffectsMainModel53_Wait),

    /* data_020e21a0 */
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 1),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 6, 0),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 29, 1),
    SC_JUMP(gDuelEffectsMainModel53_Wait),

    /* data_020e21c0 */
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 6, 1),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 29, 0),
    SC_JUMP(gDuelEffectsMainModel53_Wait),

    /* data_020e21e0 */
    SC_FLAG9(OPERAND_NUMBER, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 7, 0, 0, gDuelEffectsMainModel53Commands[114]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 7, 1, 0, gDuelEffectsMainModel53Commands[122]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 7, 2, 0, gDuelEffectsMainModel53Commands[130]),
    SC_JUMP(gDuelEffectsMainModel53Commands[130]),

    /* data_020e2210 */
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 3, 1),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 0),
    SC_JUMP(gDuelEffectsMainModel53_Wait),

    /* data_020e2230 */
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 3, 0),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 1),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 0),
    SC_JUMP(gDuelEffectsMainModel53_Wait),

    /* data_020e2250 */
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 3, 0),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
    SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 1),
    SC_JUMP(gDuelEffectsMainModel53_Wait),

    /* data_020e2270 */
    SC_MATERIAL_LIGHTS(OPERAND_NUMBER, OPERAND_NUMBER, 1, 15),
    SC_MATERIAL_LIGHTS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_MATERIAL_LIGHTS(OPERAND_NUMBER, OPERAND_NUMBER, 2, 3),
    SC_FLAG6(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainModel53_Wait),
};
