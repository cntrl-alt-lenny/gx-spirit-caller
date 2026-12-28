#include "../game/ov020_core.h"

/* The files with the texts of the quiz, for example "/Quiz/QUIZ_Exam_#.bin": the index, the
 * questions, two right answers and four wrong ones. Ov020_MakeQuizPath replaces the "#". */

extern char gOv020_PathIndx[];
extern char gOv020_PathExam[];
extern char gOv020_PathTrue0[];
extern char gOv020_PathTrue1[];
extern char gOv020_PathFalse0[];
extern char gOv020_PathFalse1[];
extern char gOv020_PathFalse2[];
extern char gOv020_PathFalse3[];

const char *gOv020_QuizFiles[8] = {
    gOv020_PathIndx,
    gOv020_PathExam,
    gOv020_PathTrue0,
    gOv020_PathTrue1,
    gOv020_PathFalse0,
    gOv020_PathFalse1,
    gOv020_PathFalse2,
    gOv020_PathFalse3,
};
