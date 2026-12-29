#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gEffectE0002MotionCommands[];
extern u32 gEffectE0002MeshTextureSelectCommands[];

u32 gEffectE0002ModelCommands4[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0002ModelCommands4[12]),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 20, -2),
    SC_SET_MESH(OPERAND_NUMBER, 8, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 58),
    SC_JUMP(gEffectE0002ModelCommands4[21]),

    /* data_020ce7d4 */
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 20, -3),
    SC_SET_MESH(OPERAND_NUMBER, 9, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 59),
    SC_JUMP(gEffectE0002ModelCommands4[21]),

    /* data_020ce7f8 */
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,
    SC_CALL(gEffectE0002MeshTextureSelectCommands),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 8),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, -1),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_COPY(50, 35),
    SC_COPY(51, 36),
    SC_COPY(52, 37),
    SC_JUMP(gEffectE0002MotionCommands),
};
