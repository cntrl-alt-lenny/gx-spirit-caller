#include "../../game/script_commands.h"

extern u32 gEffectE1125LetterCommonCommands[];
extern int gEffectE1125LetterStop;

u32 gEffectE1125Letter2Commands[] = {
    SC_SET(34, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE1125LetterCommonCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE1125LetterCommonCommands),
    SC_JUMP(gEffectE1125LetterStop),
};
