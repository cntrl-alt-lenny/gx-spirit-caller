#include "../../game/script_commands.h"

extern unsigned char gDuelEffectSubDetailUnload[];
extern u32 gDuelEffectSubDetailPosition[];
extern u32 gDuelEffectSubDetailAnimation[];
extern u32 gDuelEffectSubDetailMoveAndFade[];
extern u32 gDuelEffectSubDetailOffsetMove[];

u32 data_020e6090[43] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gDuelEffectSubDetailUnload),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x8000, 0, gDuelEffectSubDetailMoveAndFade),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 2, 2, 0, data_020e6090[14]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 3, 1, 0, data_020e6090[14]),
    SC_JUMP(gDuelEffectSubDetailOffsetMove),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, data_020e6090[20]),
    SC_UNLOAD_MODEL,
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_RETURN,

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020e6090[35]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0xc, 0, data_020e6090[29]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0x1, 0, data_020e6090[35]),

    SC_CALL(gDuelEffectSubDetailAnimation),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x800),

    SC_CALL(gDuelEffectSubDetailPosition),
    SC_SET(32, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 1, 0x1),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020e6090),
};
