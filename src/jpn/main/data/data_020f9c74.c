#include "../../game/script_commands.h"

extern int data_020f9e84;
extern ScriptSpriteData data_020fabc0[];

#define LIST_SPRITE(n) { \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE(OPERAND_NUMBER, n, data_020fabc0), \
        SC_JUMP(data_020f9e84), \
}

/* In this group, reverse the first seven definitions and keep sprite 13 last for layout. */
u32 data_020f9cec[5] = LIST_SPRITE(12);
u32 data_020f9cd8[5] = LIST_SPRITE(11);
u32 data_020f9cc4[5] = LIST_SPRITE(10);
u32 data_020f9cb0[5] = LIST_SPRITE(9);
u32 data_020f9c9c[5] = LIST_SPRITE(8);
u32 data_020f9c88[5] = LIST_SPRITE(7);
u32 data_020f9c74[5] = LIST_SPRITE(5);
u32 data_020f9d00[5] = LIST_SPRITE(13);
