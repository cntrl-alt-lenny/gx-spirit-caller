#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0014Model5FinishCommands[];
extern u32 gEffectE0014ValueSelectCommands[];

u32 gEffectE0014ModelCommands5[] = {
    SC_WAIT(OPERAND_NUMBER, 6),
    SC_SET(48, 1),
    SC_CALL(gEffectE0014ValueSelectCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GE, 45, 10, 0, gEffectE0014ModelCommands5[8]),
    SC_STOP,

    /* data_020d09d0 */
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 45, 10),
    SC_CALCULATE(OPERAND_NUMBER, SC_REMAINDER, 45, 10),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, gEffectNumberMeshes.entries, 0x1000, 0x0),
    SC_FILE_LIST(OPERAND_VALUE, 45, gEffectE0014NumberGlyphPaths),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, 13),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 16),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 128, 128, 128),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_ASYNC, 6, 31, 0, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, gEffectE0014Model5FinishCommands),
    SC_WAIT(OPERAND_NUMBER, 61),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 6, 128, 0, 128),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
