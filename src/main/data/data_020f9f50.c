#include "game/script_commands.h"

extern int data_020f9f64;
extern ScriptSpriteData data_020faca0[];

u32 data_020f9f50[5] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 2, data_020faca0),
    SC_JUMP(data_020f9f64),
};
