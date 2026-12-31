#include "../game/ov018_strings.h"
#include "../game/ov018_core.h"

/* The backgrounds. The Japanese title is "Spirit Summoner", the others "Spirit Caller". */
char *gOv018_BgFiles[VERSIONS][BG_FILES] = {
    {
        gOv018_PathGx1J, gOv018_PathSs1J, gOv018_PathGx2J, gOv018_PathSs2J,
        gOv018_PathTitleJ, gOv018_PathMaruC, gOv018_PathUeGamen, gOv018_PathSitaGamen,
    },
    {
        gOv018_PathGx1E, gOv018_PathSc1E, gOv018_PathGx2E, gOv018_PathSc2E,
        gOv018_PathTitleE, gOv018_PathMaruCE, gOv018_PathUeGamen, gOv018_PathSitaGamen,
    },
    {
        gOv018_PathGx1E, gOv018_PathSc1E, gOv018_PathGx2E, gOv018_PathSc2E,
        gOv018_PathTitleE, gOv018_PathMaruCE, gOv018_PathUeGamen, gOv018_PathSitaGamen,
    },
};
