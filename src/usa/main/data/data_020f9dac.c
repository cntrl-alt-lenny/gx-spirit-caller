#include "../../game/script_commands.h"

extern int data_020f9e84;
extern ScriptSpriteData data_020fabc0[];

#define LIST_SPRITE_AT(n) { \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE_AT(OPERAND_NUMBER, n, data_020fabc0, 0, 1024), \
        SC_JUMP(data_020f9e84), \
}

/* In this group, reverse the first six definitions and keep sprite 13 last for layout. */
u32 data_020f9e38[7] = LIST_SPRITE_AT(12);
u32 data_020f9e1c[7] = LIST_SPRITE_AT(11);
u32 data_020f9e00[7] = LIST_SPRITE_AT(10);
u32 data_020f9de4[7] = LIST_SPRITE_AT(9);
u32 data_020f9dc8[7] = LIST_SPRITE_AT(8);
u32 data_020f9dac[7] = LIST_SPRITE_AT(7);
u32 data_020f9e54[7] = LIST_SPRITE_AT(13);
