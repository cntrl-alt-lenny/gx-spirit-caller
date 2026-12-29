#include "../../game/script_commands.h"

extern int gEffectE1112ModelBStop;
extern u32 gEffectE1112Model2BCommands[];
extern ScriptModelData gEffectModelData[];

u32 gEffectE1112ModelBCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 1, 0, gEffectE1112Model2BCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 4, 0, gEffectE1112ModelBStop),
    SC_LOAD_MODEL(OPERAND_NUMBER, 123, gEffectModelData),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 2, 0, gEffectE1112ModelBCommands[20]),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),

    /* data_020d45c8 */
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_UNLOAD_MODEL,
};
