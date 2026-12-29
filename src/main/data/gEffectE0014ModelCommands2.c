#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0014Model2RevealCommands[];
extern u32 gEffectE0014ValueSelectCommands[];

u32 gEffectE0014ModelCommands2[] = {
    SC_SET(48, 0),
    SC_CALL(gEffectE0014ValueSelectCommands),
    SC_SET_MESH(OPERAND_NUMBER, 0, gEffectNumberMeshes.entries),
    SC_FILE_LIST(OPERAND_NUMBER, 10, gEffectE0014NumberGlyphPaths),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 224, 224, 224),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 12),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, gEffectE0014Model2RevealCommands),
    SC_COPY(38, 35),
    SC_COPY(39, 36),
    SC_COPY(40, 37),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 39, 64),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
    SC_COPY(39, 36),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 39, 37),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 30, 38, 39, 40),
    SC_WAIT(OPERAND_NUMBER, 35),
    SC_COPY(39, 36),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 39, 5),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 10, 38, 39, 40),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
