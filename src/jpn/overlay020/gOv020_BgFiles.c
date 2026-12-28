#include "../game/ov020_core.h"

/* The backgrounds of the quiz. 4bg and 3bg are for four and three answers; "ue" is Japanese for
 * "upper". The order is the Background enum of ov020_quiz.c. */

extern char gOv020_PathBgUe[];
extern char gOv020_Path4bg1[];
extern char gOv020_Path4bg2[];
extern char gOv020_Path3bg1[];
extern char gOv020_Path3bg2[];
extern char gOv020_PathCursor[];

const char *gOv020_BgFiles[6] = {
    gOv020_PathBgUe,
    gOv020_Path4bg1,
    gOv020_Path4bg2,
    gOv020_Path3bg1,
    gOv020_Path3bg2,
    gOv020_PathCursor,
};
