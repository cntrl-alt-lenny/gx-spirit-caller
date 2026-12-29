#include "../../game/script_commands.h"

extern unsigned char gEffectE1015TextureMatrix1[];
extern unsigned char gEffectE1015TextureMatrix2[];
extern unsigned char gEffectE1015Variant2Commands[];
extern ScriptModelData gEffectModelData[];

u32 gEffectE1015ModelCommands0[] = {
    SC_CALL(gEffectE1015ModelCommands0[28]),
    SC_LOAD_MODEL(OPERAND_NUMBER, 92, gEffectModelData),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 12),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
    SC_SET(48, 0),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_ROTATE(OPERAND_VALUE, SC_BLOCK, 0, 48, 48, 41),
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
    SC_TEXTURE_MATRIX(OPERAND_NUMBER, 1, gEffectE1015TextureMatrix1),
    SC_TEXTURE_MATRIX(OPERAND_NUMBER, 2, gEffectE1015TextureMatrix2),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 12, 0),
    SC_WAIT(OPERAND_NUMBER, 30),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,

    /* data_020d28f0 */
    SC_COPY(41, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 41, 256),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 41, 255),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 41, -1),
    SC_COPY(48, 41),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 48, -4),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 35, 48),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 41, 4),
    SC_SET(42, 5),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE1015ModelCommands0[54]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, gEffectE1015ModelCommands0[56]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE1015Variant2Commands),

    /* data_020d2958 */
    SC_SET(42, 5),
    SC_RETURN,

    /* data_020d2960 */
    SC_SET(42, 7),
    SC_RETURN,
};
