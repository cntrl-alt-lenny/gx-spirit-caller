#include "../../game/script_commands.h"

extern u32 gEffectE1138ValueCommands[];
extern u32 gEffectE1138PositionOffset[];
extern ScriptModelData gEffectModelData[];

u32 gEffectE1138ModelCommands[] = {
    SC_SET(48, 4),
    SC_CALL(gEffectE1138ValueCommands),
    SC_SET(48, 0),
    SC_CALL(gEffectE1138ValueCommands),
    SC_CALL(gEffectE1138PositionOffset),
    SC_SET(46, 141),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, gEffectE1138ModelCommands[13]),
    SC_SET(46, 138),

    /* data_020d52a4 */
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 46, 44),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, gEffectE1138ModelCommands[33]),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
    SC_WAIT(OPERAND_NUMBER, 65),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 10, 35, 36, 37),
    SC_WAIT(OPERAND_NUMBER, 15),
    SC_UNLOAD_MODEL,
    SC_STOP,

    /* data_020d52f4 */
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_WAIT(OPERAND_NUMBER, 20),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 30, 38, 39, 40),
    SC_WAIT(OPERAND_NUMBER, 40),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
