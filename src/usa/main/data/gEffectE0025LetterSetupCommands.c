#include "../../game/effect_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gEffectE0025LetterSetupCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025LetterSetupCommands[7]),
    SC_COPY(44, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
    SC_WAIT(OPERAND_VALUE, 44),

    /* data_020d1868 */
    SC_SET(35, 0),
    SC_SET(36, 122),
    SC_SET(37, 140),
    SC_SET(42, 12),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025LetterSetupCommands[17]),
    SC_CALL(gEffectE0025GroupLayoutCommands),
    SC_SET(42, 6),

    /* data_020d1890 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE0025LetterSetupCommands[31]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025LetterSetupCommands[31]),
    SC_SET(46, 56),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 46, 34),
    SC_LOAD_SHARED(OPERAND_VALUE, 46, gEffectModelData, -1, 10),
    SC_JUMP(gEffectE0025LetterTransformCommands),

    /* data_020d18c8 */
    SC_SET(46, 49),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 46, 34),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
    SC_JUMP(gEffectE0025LetterTransformCommands),
};
