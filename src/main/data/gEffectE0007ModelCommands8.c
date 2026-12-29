#include "game/script_commands.h"

extern unsigned char gEffectE0007Model8StopCommands[];
extern ScriptModelData gEffectModelData[];

u32 gEffectE0007ModelCommands8[] = {
    SC_COPY(48, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 48, 255),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 1, 0, gEffectE0007Model8StopCommands),
    SC_LOAD_SHARED(OPERAND_NUMBER, 18, gEffectModelData, 6, 6),
    SC_SET_POSITION(OPERAND_NUMBER, 36, 148, 224),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 35),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
};
