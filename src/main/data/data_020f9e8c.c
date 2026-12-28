#include "game/script_commands.h"

extern int data_020f9f64;
extern ScriptSpriteData data_020faca0[];

#define LIST_SPRITE_AT(n) { \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE_AT(OPERAND_NUMBER, n, data_020faca0, 0, 1024), \
        SC_JUMP(data_020f9f64), \
}

/* In this group, reverse the first six definitions and keep sprite 13 last for layout. */
u32 data_020f9f18[7] = LIST_SPRITE_AT(12);
u32 data_020f9efc[7] = LIST_SPRITE_AT(11);
u32 data_020f9ee0[7] = LIST_SPRITE_AT(10);
u32 data_020f9ec4[7] = LIST_SPRITE_AT(9);
u32 data_020f9ea8[7] = LIST_SPRITE_AT(8);
u32 data_020f9e8c[7] = LIST_SPRITE_AT(7);
u32 data_020f9f34[7] = LIST_SPRITE_AT(13);
