#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern u32 gEffectE1138ValueCommands[];

u32 gEffectE1138Units1Commands[] = {
    SC_WAIT(OPERAND_NUMBER, 6),
    SC_SET(48, 1),
    SC_CALL(gEffectE1138ValueCommands),
    SC_SET(46, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GE, 45, 10, 0, gEffectE1138Units1Commands[9]),
    SC_SET(46, 0),

    /* data_020d581c */
    SC_CALCULATE(OPERAND_NUMBER, SC_REMAINDER, 45, 10),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, gEffectNumberMeshes.entries, 0x1400, 0x0),
    SC_FILE_LIST(OPERAND_VALUE, 45, gEffectE1138DigitTexturePaths),
    SC_SET_VERTICES(OPERAND_VALUE, 46, gEffectNumberMeshes.entries),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, 16),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 16),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 128, 128, 128),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_ASYNC, 6, 31, 0, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, gEffectE1138Units1Scale),
    SC_WAIT(OPERAND_NUMBER, 61),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 6, 128, 0, 128),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
