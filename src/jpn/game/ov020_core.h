/* game/ov020_core.h: overlay 20, the quiz.
 *
 * Ten questions about cards and rules, with three or four answers each and a time limit. The
 * files are in /Quiz. The table of scenes in main (gSceneTable) calls it the promotion exam
 * ("shinkyuu shiken") and lists two entries: the quiz and a check that does nothing.
 *
 * Declared here: the functions and data that more than one file of the overlay uses. */
#ifndef GAME_OV020_CORE_H_
#define GAME_OV020_CORE_H_

#include "game/types.h"

/* A step of the scene runs once a frame and returns 1 when it is finished. */
typedef int (*Ov020Step)(void);

/* The files with the texts of the quiz: gOv020_QuizFiles[]. */
enum {
    QUIZ_FILE_INDEX,
    QUIZ_FILE_TEXTS                 /* the question; its two right and four wrong answers follow */
};

extern const char *gOv020_BgFiles[6];
extern const char *gOv020_QuizFiles[8];
extern Ov020Step gOv020_QuizSteps[];

/* The steps, in order. */
extern int Ov020_InitQuiz(void);
extern int Ov020_LoadQuizGraphics(void);
extern int Ov020_FadeInQuiz(void);
extern int Ov020_RunQuizRounds(void);
extern int Ov020_FadeOutQuiz(void);
extern int Ov020_FinishQuiz(void);

extern int Ov020_ExpandNameCodes(char *dest, signed char *src);
extern void Ov020_MakeQuizPath(char *path, int file);
extern void Ov020_LoadQuizIndex(int **index);

extern void Ov020_Rgb555ToHsv(int rgb555, int *hue, int *saturation, int *value);
extern u16 Ov020_HsvToRgb555(int hue, int saturation, int value);
extern void Ov020_RotateHues(u16 *src, u16 *dest, u32 countAndAngle);

#endif /* GAME_OV020_CORE_H_ */
