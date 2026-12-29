#ifndef GAME_PICTURE_FILES_H_
#define GAME_PICTURE_FILES_H_

#include "game/types.h"

extern u32 gRecipeFrameBrightnessScript[9];
extern u32 gRecipeFrameFirstBackgroundScript[7];
extern u32 gRecipeFrameSecondBackgroundScript[7];
extern u32 gRecipeFrameSpriteScript[19];
extern char gLzPathMarker[4];    /* ".LZ", in the name of a compressed file */
extern char gPackIndexPathFormat[20];
extern char gPackNamesPathFormat[20];
extern char gPackTextPathFormat[20];
extern u32 gModelPaletteSkipMask;    /* palettes to skip in the next model */
extern char gGoToSchoolR1ScriptName[24];
extern char gGoToTestPart2ScriptName[20];
extern char gGoToTest0ScriptName[20];
extern char gGoToTestRPart2ScriptName[24];
extern u32 gDisplayCardModelCommands0[17];
extern u32 gDisplayCardModelCommands1[16];
extern u32 gDisplayCardModelCommands2[19];

#endif /* GAME_PICTURE_FILES_H_ */
