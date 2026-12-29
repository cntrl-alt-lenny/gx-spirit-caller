#include "../../game/duel_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gDuelEffectSubDetailUpdateLoop[43] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gDuelEffectSubDetailUnload),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x8000, 0, gDuelEffectSubDetailMoveAndFade),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 2, 2, 0, gDuelEffectSubDetailUpdateLoop[14]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 3, 1, 0, gDuelEffectSubDetailUpdateLoop[14]),
    SC_JUMP(gDuelEffectSubDetailOffsetMove),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, gDuelEffectSubDetailUpdateLoop[20]),
    SC_UNLOAD_MODEL,
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_RETURN,

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, gDuelEffectSubDetailUpdateLoop[35]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0xc, 0, gDuelEffectSubDetailUpdateLoop[29]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0x1, 0, gDuelEffectSubDetailUpdateLoop[35]),

    SC_CALL(gDuelEffectSubDetailAnimation),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x800),

    SC_CALL(gDuelEffectSubDetailPosition),
    SC_SET(32, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 1, 0x1),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectSubDetailUpdateLoop),
};
