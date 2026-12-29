#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0013Model1FinishCommands[];
extern u32 gEffectE0013ValueSplitCommands[];

u32 gEffectE0013ModelCommands1[] = {
    SC_WAIT(OPERAND_NUMBER, 15),
    SC_CALL(gEffectE0013ValueSplitCommands),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 45, -1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 48, 4, 0, gEffectE0013ModelCommands1[10]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 45, 2),

    /* data_020cfe2c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_GE, 45, 10, 0, gEffectE0013ModelCommands1[14]),
    SC_STOP,

    /* data_020cfe3c */
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 45, 10),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, gEffectNumberMeshes.entries, 0x0, 0x0),
    SC_FILE_LIST(OPERAND_VALUE, 45, gEffectE0013NumberGlyphPaths),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 48, 1, 0, gEffectE0013ModelCommands1[36]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, 29),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 64),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_JUMP(gEffectE0013Model1FinishCommands),

    /* data_020cfe94 */
    SC_SET_POSITION(OPERAND_NUMBER, 30, 177, 228),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_JUMP(gEffectE0013Model1FinishCommands),
};
