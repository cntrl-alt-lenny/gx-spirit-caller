#include "../game/ov020_strings.h"
#include "../game/ov020_core.h"

/* The files with the texts of the quiz, for example "/Quiz/QUIZ_Exam_#.bin": the index, the
 * questions, two right answers and four wrong ones. Ov020_MakeQuizPath replaces the "#". */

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
