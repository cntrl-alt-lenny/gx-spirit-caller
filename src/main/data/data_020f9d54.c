#include "game/script_commands.h"

extern int data_020f9f64;
extern ScriptSpriteData data_020faca0[];

#define LIST_SPRITE(n) { \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE(OPERAND_NUMBER, n, data_020faca0), \
        SC_JUMP(data_020f9f64), \
}

/* In this group, reverse the first seven definitions and keep sprite 13 last for layout. */
u32 data_020f9dcc[5] = LIST_SPRITE(12);
u32 data_020f9db8[5] = LIST_SPRITE(11);
u32 data_020f9da4[5] = LIST_SPRITE(10);
u32 data_020f9d90[5] = LIST_SPRITE(9);
u32 data_020f9d7c[5] = LIST_SPRITE(8);
u32 data_020f9d68[5] = LIST_SPRITE(7);
u32 data_020f9d54[5] = LIST_SPRITE(5);
u32 data_020f9de0[5] = LIST_SPRITE(13);
