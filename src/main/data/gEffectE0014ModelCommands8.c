#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0014Model8RevealCommands[];
extern u32 gEffectE0014ValueSelectCommands[];

u32 gEffectE0014ModelCommands8[] = {
    SC_WAIT(OPERAND_NUMBER, 6),
    SC_SET(48, 2),
    SC_CALL(gEffectE0014ValueSelectCommands),
    SC_SET(46, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GE, 45, 10, 0, gEffectE0014ModelCommands8[9]),
    SC_SET(46, 0),

    /* data_020d0c48 */
    SC_CALCULATE(OPERAND_NUMBER, SC_REMAINDER, 45, 10),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, gEffectNumberMeshes.entries, 0x1c00, 0x0),
    SC_FILE_LIST(OPERAND_VALUE, 45, gEffectE0014NumberGlyphPaths),
    SC_SET_VERTICES(OPERAND_VALUE, 46, gEffectNumberMeshes.entries),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, 16),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 16),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, gEffectE0014Model8RevealCommands),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 128, 0, 128),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 64),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 6, 128, 128, 128),
    SC_WAIT(OPERAND_NUMBER, 14),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
