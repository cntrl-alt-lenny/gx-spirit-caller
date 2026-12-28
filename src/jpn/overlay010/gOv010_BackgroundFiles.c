#include "../game/ov010_core.h"

extern char gOv010_PathAcademyUe[], gOv010_PathTutorialBg[], gOv010_PathPuzzleBg[],
    gOv010_PathNormalBg[], gOv010_PathMailUe[], gOv010_PathDetailBarBg[];

/* In the order of BG_FILE_... "normal" and "mail" are not used here. */
char *gOv010_BackgroundFiles[BG_FILES] = {
    gOv010_PathAcademyUe,
    gOv010_PathTutorialBg,
    gOv010_PathPuzzleBg,
    gOv010_PathNormalBg,
    gOv010_PathMailUe,
    gOv010_PathDetailBarBg,
};
