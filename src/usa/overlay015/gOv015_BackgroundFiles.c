#include "../game/ov015_core.h"

extern char gOv015_PathAcademyUe[], gOv015_PathTutorialBg[], gOv015_PathPuzzleBg[],
    gOv015_PathNormalBg[], gOv015_PathMailUe[], gOv015_PathDetailBarBg[];

/* In the order of BG_FILE_... The mail only loads "mail" and "normal". */
char *gOv015_BackgroundFiles[BG_FILES] = {
    gOv015_PathAcademyUe,
    gOv015_PathTutorialBg,
    gOv015_PathPuzzleBg,
    gOv015_PathNormalBg,
    gOv015_PathMailUe,
    gOv015_PathDetailBarBg,
};
