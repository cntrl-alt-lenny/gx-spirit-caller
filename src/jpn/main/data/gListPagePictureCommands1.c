#include "../../game/script_commands.h"

extern u32 gListPagePictureInit[];
extern ScriptSpriteData gTrunkSprites[];

#define LIST_PICTURE(start, n) { \
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1), \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE_AT(OPERAND_NUMBER, 1, gTrunkSprites, 1024 * (n), 0), \
        SC_CALL(gListPagePictureInit), \
        SC_UNLOAD_SPRITE, \
        SC_JUMP(start), \
}

/* Define pictures 38 to 1 backwards and 39 last to place them in order from 1 to 39 here. */
u32 gListPagePictureCommands38[12] = LIST_PICTURE(gListPagePictureCommands38, 38);
u32 gListPagePictureCommands37[12] = LIST_PICTURE(gListPagePictureCommands37, 37);
u32 gListPagePictureCommands36[12] = LIST_PICTURE(gListPagePictureCommands36, 36);
u32 gListPagePictureCommands35[12] = LIST_PICTURE(gListPagePictureCommands35, 35);
u32 gListPagePictureCommands34[12] = LIST_PICTURE(gListPagePictureCommands34, 34);
u32 gListPagePictureCommands33[12] = LIST_PICTURE(gListPagePictureCommands33, 33);
u32 gListPagePictureCommands32[12] = LIST_PICTURE(gListPagePictureCommands32, 32);
u32 gListPagePictureCommands31[12] = LIST_PICTURE(gListPagePictureCommands31, 31);
u32 gListPagePictureCommands30[12] = LIST_PICTURE(gListPagePictureCommands30, 30);
u32 gListPagePictureCommands29[12] = LIST_PICTURE(gListPagePictureCommands29, 29);
u32 gListPagePictureCommands28[12] = LIST_PICTURE(gListPagePictureCommands28, 28);
u32 gListPagePictureCommands27[12] = LIST_PICTURE(gListPagePictureCommands27, 27);
u32 gListPagePictureCommands26[12] = LIST_PICTURE(gListPagePictureCommands26, 26);
u32 gListPagePictureCommands25[12] = LIST_PICTURE(gListPagePictureCommands25, 25);
u32 gListPagePictureCommands24[12] = LIST_PICTURE(gListPagePictureCommands24, 24);
u32 gListPagePictureCommands23[12] = LIST_PICTURE(gListPagePictureCommands23, 23);
u32 gListPagePictureCommands22[12] = LIST_PICTURE(gListPagePictureCommands22, 22);
u32 gListPagePictureCommands21[12] = LIST_PICTURE(gListPagePictureCommands21, 21);
u32 gListPagePictureCommands20[12] = LIST_PICTURE(gListPagePictureCommands20, 20);
u32 gListPagePictureCommands19[12] = LIST_PICTURE(gListPagePictureCommands19, 19);
u32 gListPagePictureCommands18[12] = LIST_PICTURE(gListPagePictureCommands18, 18);
u32 gListPagePictureCommands17[12] = LIST_PICTURE(gListPagePictureCommands17, 17);
u32 gListPagePictureCommands16[12] = LIST_PICTURE(gListPagePictureCommands16, 16);
u32 gListPagePictureCommands15[12] = LIST_PICTURE(gListPagePictureCommands15, 15);
u32 gListPagePictureCommands14[12] = LIST_PICTURE(gListPagePictureCommands14, 14);
u32 gListPagePictureCommands13[12] = LIST_PICTURE(gListPagePictureCommands13, 13);
u32 gListPagePictureCommands12[12] = LIST_PICTURE(gListPagePictureCommands12, 12);
u32 gListPagePictureCommands11[12] = LIST_PICTURE(gListPagePictureCommands11, 11);
u32 gListPagePictureCommands10[12] = LIST_PICTURE(gListPagePictureCommands10, 10);
u32 gListPagePictureCommands9[12] = LIST_PICTURE(gListPagePictureCommands9, 9);
u32 gListPagePictureCommands8[12] = LIST_PICTURE(gListPagePictureCommands8, 8);
u32 gListPagePictureCommands7[12] = LIST_PICTURE(gListPagePictureCommands7, 7);
u32 gListPagePictureCommands6[12] = LIST_PICTURE(gListPagePictureCommands6, 6);
u32 gListPagePictureCommands5[12] = LIST_PICTURE(gListPagePictureCommands5, 5);
u32 gListPagePictureCommands4[12] = LIST_PICTURE(gListPagePictureCommands4, 4);
u32 gListPagePictureCommands3[12] = LIST_PICTURE(gListPagePictureCommands3, 3);
u32 gListPagePictureCommands2[12] = LIST_PICTURE(gListPagePictureCommands2, 2);
u32 gListPagePictureCommands1[12] = LIST_PICTURE(gListPagePictureCommands1, 1);
u32 gListPagePictureCommands39[12] = LIST_PICTURE(gListPagePictureCommands39, 39);
