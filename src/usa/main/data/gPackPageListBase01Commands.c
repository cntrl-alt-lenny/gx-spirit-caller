#include "../../game/script_commands.h"

extern ScriptBackgroundData gTrunkBackgrounds[];
extern int gPackPageListBackgroundClearValue33;

u32 gPackPageListBase01Commands[12] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_BG_LAYER(OPERAND_NUMBER, 4),
    SC_SET(44, 29),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x800, 0, gPackPageListBackgroundClearValue33),
    SC_BACKGROUND(OPERAND_VALUE, 44, gTrunkBackgrounds),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_JUMP(gPackPageListBackgroundClearValue33),
};
