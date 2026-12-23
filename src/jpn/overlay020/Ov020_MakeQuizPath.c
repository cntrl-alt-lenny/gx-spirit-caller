#include "../game/ov020_core.h"

typedef struct {
    int unk00;
    u32 language : 3;
} Save;

extern Save data_02104e6c;

extern const char *gOv020_QuizFiles[];
extern const char gOv020_LanguageMark[];        /* "#" */
extern const char gOv020_LanguageLetters[];     /* "JEGFIS" */

extern char *STD_CopyString(char *dest, const char *src);
extern char *STD_SearchString(char *string, const char *part);

/* Writes the path of one of the quiz files, with the letter of the current language in place of
 * the "#". */
void Ov020_MakeQuizPath(char *path, int file) {
    char *mark;

    STD_CopyString(path, gOv020_QuizFiles[file]);
    mark = STD_SearchString(path, gOv020_LanguageMark);
    *mark = gOv020_LanguageLetters[data_02104e6c.language];
}
