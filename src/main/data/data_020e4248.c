#include "game/script_commands.h"

extern u32 data_020e4294[];
extern u32 data_020e434c[];
extern u32 data_020e436c[];
extern u32 data_020e4460[];
extern unsigned char data_020e4504[];

u32 data_020e4248[] = {
    SC_SET(33, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALL(data_020e4504),
    SC_CALL(data_020e434c),
    SC_CALL(data_020e436c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -2049),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 2048),
    SC_CALL(data_020e4460),
    SC_JUMP(data_020e4294),
};
