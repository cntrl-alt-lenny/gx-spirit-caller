#include "../../game/script_commands.h"

extern u32 data_020f9814[];
extern ScriptSpriteData data_020fabc0[];

#define LIST_PICTURE(start, n) { \
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1), \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE_AT(OPERAND_NUMBER, 1, data_020fabc0, 1024 * (n), 0), \
        SC_CALL(data_020f9814), \
        SC_UNLOAD_SPRITE, \
        SC_JUMP(start), \
}

/* Define pictures 38 to 1 backwards and 39 last to place them in order from 1 to 39 here. */
u32 data_020f97b4[12] = LIST_PICTURE(data_020f97b4, 38);
u32 data_020f9784[12] = LIST_PICTURE(data_020f9784, 37);
u32 data_020f9754[12] = LIST_PICTURE(data_020f9754, 36);
u32 data_020f9724[12] = LIST_PICTURE(data_020f9724, 35);
u32 data_020f96f4[12] = LIST_PICTURE(data_020f96f4, 34);
u32 data_020f96c4[12] = LIST_PICTURE(data_020f96c4, 33);
u32 data_020f9694[12] = LIST_PICTURE(data_020f9694, 32);
u32 data_020f9664[12] = LIST_PICTURE(data_020f9664, 31);
u32 data_020f9634[12] = LIST_PICTURE(data_020f9634, 30);
u32 data_020f9604[12] = LIST_PICTURE(data_020f9604, 29);
u32 data_020f95d4[12] = LIST_PICTURE(data_020f95d4, 28);
u32 data_020f95a4[12] = LIST_PICTURE(data_020f95a4, 27);
u32 data_020f9574[12] = LIST_PICTURE(data_020f9574, 26);
u32 data_020f9544[12] = LIST_PICTURE(data_020f9544, 25);
u32 data_020f9514[12] = LIST_PICTURE(data_020f9514, 24);
u32 data_020f94e4[12] = LIST_PICTURE(data_020f94e4, 23);
u32 data_020f94b4[12] = LIST_PICTURE(data_020f94b4, 22);
u32 data_020f9484[12] = LIST_PICTURE(data_020f9484, 21);
u32 data_020f9454[12] = LIST_PICTURE(data_020f9454, 20);
u32 data_020f9424[12] = LIST_PICTURE(data_020f9424, 19);
u32 data_020f93f4[12] = LIST_PICTURE(data_020f93f4, 18);
u32 data_020f93c4[12] = LIST_PICTURE(data_020f93c4, 17);
u32 data_020f9394[12] = LIST_PICTURE(data_020f9394, 16);
u32 data_020f9364[12] = LIST_PICTURE(data_020f9364, 15);
u32 data_020f9334[12] = LIST_PICTURE(data_020f9334, 14);
u32 data_020f9304[12] = LIST_PICTURE(data_020f9304, 13);
u32 data_020f92d4[12] = LIST_PICTURE(data_020f92d4, 12);
u32 data_020f92a4[12] = LIST_PICTURE(data_020f92a4, 11);
u32 data_020f9274[12] = LIST_PICTURE(data_020f9274, 10);
u32 data_020f9244[12] = LIST_PICTURE(data_020f9244, 9);
u32 data_020f9214[12] = LIST_PICTURE(data_020f9214, 8);
u32 data_020f91e4[12] = LIST_PICTURE(data_020f91e4, 7);
u32 data_020f91b4[12] = LIST_PICTURE(data_020f91b4, 6);
u32 data_020f9184[12] = LIST_PICTURE(data_020f9184, 5);
u32 data_020f9154[12] = LIST_PICTURE(data_020f9154, 4);
u32 data_020f9124[12] = LIST_PICTURE(data_020f9124, 3);
u32 data_020f90f4[12] = LIST_PICTURE(data_020f90f4, 2);
u32 data_020f90c4[12] = LIST_PICTURE(data_020f90c4, 1);
u32 data_020f97e4[12] = LIST_PICTURE(data_020f97e4, 39);
