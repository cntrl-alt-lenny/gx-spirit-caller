#include "game/script_commands.h"

extern u32 data_020f98f4[];
extern ScriptSpriteData data_020faca0[];

#define LIST_PICTURE(start, n) { \
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1), \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE_AT(OPERAND_NUMBER, 1, data_020faca0, 1024 * (n), 0), \
        SC_CALL(data_020f98f4), \
        SC_UNLOAD_SPRITE, \
        SC_JUMP(start), \
}

/* Define pictures 38 to 1 backwards and 39 last to place them in order from 1 to 39 here. */
u32 data_020f9894[12] = LIST_PICTURE(data_020f9894, 38);
u32 data_020f9864[12] = LIST_PICTURE(data_020f9864, 37);
u32 data_020f9834[12] = LIST_PICTURE(data_020f9834, 36);
u32 data_020f9804[12] = LIST_PICTURE(data_020f9804, 35);
u32 data_020f97d4[12] = LIST_PICTURE(data_020f97d4, 34);
u32 data_020f97a4[12] = LIST_PICTURE(data_020f97a4, 33);
u32 data_020f9774[12] = LIST_PICTURE(data_020f9774, 32);
u32 data_020f9744[12] = LIST_PICTURE(data_020f9744, 31);
u32 data_020f9714[12] = LIST_PICTURE(data_020f9714, 30);
u32 data_020f96e4[12] = LIST_PICTURE(data_020f96e4, 29);
u32 data_020f96b4[12] = LIST_PICTURE(data_020f96b4, 28);
u32 data_020f9684[12] = LIST_PICTURE(data_020f9684, 27);
u32 data_020f9654[12] = LIST_PICTURE(data_020f9654, 26);
u32 data_020f9624[12] = LIST_PICTURE(data_020f9624, 25);
u32 data_020f95f4[12] = LIST_PICTURE(data_020f95f4, 24);
u32 data_020f95c4[12] = LIST_PICTURE(data_020f95c4, 23);
u32 data_020f9594[12] = LIST_PICTURE(data_020f9594, 22);
u32 data_020f9564[12] = LIST_PICTURE(data_020f9564, 21);
u32 data_020f9534[12] = LIST_PICTURE(data_020f9534, 20);
u32 data_020f9504[12] = LIST_PICTURE(data_020f9504, 19);
u32 data_020f94d4[12] = LIST_PICTURE(data_020f94d4, 18);
u32 data_020f94a4[12] = LIST_PICTURE(data_020f94a4, 17);
u32 data_020f9474[12] = LIST_PICTURE(data_020f9474, 16);
u32 data_020f9444[12] = LIST_PICTURE(data_020f9444, 15);
u32 data_020f9414[12] = LIST_PICTURE(data_020f9414, 14);
u32 data_020f93e4[12] = LIST_PICTURE(data_020f93e4, 13);
u32 data_020f93b4[12] = LIST_PICTURE(data_020f93b4, 12);
u32 data_020f9384[12] = LIST_PICTURE(data_020f9384, 11);
u32 data_020f9354[12] = LIST_PICTURE(data_020f9354, 10);
u32 data_020f9324[12] = LIST_PICTURE(data_020f9324, 9);
u32 data_020f92f4[12] = LIST_PICTURE(data_020f92f4, 8);
u32 data_020f92c4[12] = LIST_PICTURE(data_020f92c4, 7);
u32 data_020f9294[12] = LIST_PICTURE(data_020f9294, 6);
u32 data_020f9264[12] = LIST_PICTURE(data_020f9264, 5);
u32 data_020f9234[12] = LIST_PICTURE(data_020f9234, 4);
u32 data_020f9204[12] = LIST_PICTURE(data_020f9204, 3);
u32 data_020f91d4[12] = LIST_PICTURE(data_020f91d4, 2);
u32 data_020f91a4[12] = LIST_PICTURE(data_020f91a4, 1);
u32 data_020f98c4[12] = LIST_PICTURE(data_020f98c4, 39);
