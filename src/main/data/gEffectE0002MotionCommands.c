#include "game/script_commands.h"

extern int gEffectE0002UnloadReturnCommands;
extern u32 gEffectE0002PositionCommands[];
extern unsigned char gEffectE0002AlphaCommands[];

u32 gEffectE0002MotionCommands[] = {
    SC_COPY(51, 36),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, 2),
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
    SC_SET(48, 0),

    /* data_020cea04 */
    SC_CALL(gEffectE0002MotionCommands[42]),
    SC_CALL(gEffectE0002PositionCommands),
    SC_CALL(gEffectE0002AlphaCommands),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, gEffectE0002MotionCommands[21]),
    SC_JUMP(gEffectE0002MotionCommands[7]),

    /* data_020cea3c */
    SC_COPY(51, 36),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, -2),
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
    SC_SET(48, 0),

    /* data_020cea58 */
    SC_CALL(gEffectE0002MotionCommands[42]),
    SC_CALL(gEffectE0002PositionCommands),
    SC_CALL(gEffectE0002AlphaCommands),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, gEffectE0002MotionCommands),
    SC_JUMP(gEffectE0002MotionCommands[28]),

    /* data_020cea90 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0002MotionCommands[51]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 1, 0, gEffectE0002UnloadReturnCommands),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,

    /* data_020ceab4 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 2, 0, gEffectE0002UnloadReturnCommands),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
