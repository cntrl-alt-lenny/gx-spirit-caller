/* Wireless settings. */
#ifndef GAME_OV004_MOVE_OPTIONS_H_
#define GAME_OV004_MOVE_OPTIONS_H_

#include "game/types.h"

/* What the caller hands over: as MbProgram of game/mb_program.h, with the number of this
 * console's language in place of the players. */
typedef struct {
    const char *filePath;
    const u16 *title;
    const u16 *description;
    const char *pictureFile;
    const char *colourFile;
    u32 gameId;
    u8 languageDigit;
} MoveOptions;

extern MoveOptions gOv004_MoveParams;

#endif
