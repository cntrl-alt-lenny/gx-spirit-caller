#include "../../game/script_commands.h"

extern unsigned char gDuelEffectSubDetailUnload[];

u32 gDuelEffectSubDetailMoveAndFade[17] = {
    SC_COPY(48, 36),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, -64),
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 35, 35, 48, 37),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_ASYNC, 35, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 35),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 7),
    SC_JUMP(gDuelEffectSubDetailUnload),
};
