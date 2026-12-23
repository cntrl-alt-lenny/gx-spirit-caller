#include "game/ov020_core.h"

/* The steps of the quiz scene; Ov020_RunQuizScene walks through them. */
Ov020Step gOv020_QuizSteps[7] = {
    Ov020_InitQuiz,
    Ov020_LoadQuizGraphics,
    func_ov020_021ac4fc,
    func_ov020_021ac71c,
    Ov020_FadeOutQuiz,
    Ov020_FinishQuiz,
    0,
};
