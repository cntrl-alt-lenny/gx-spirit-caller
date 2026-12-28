#include "game/ov020_core.h"
#include <nitro/std.h>

#include "game/scene2d.h"

extern char gOv020_LanguageMark[];        /* "#" */
extern const char gOv020_LanguageLetters[];     /* "JEGFIS" */

extern char *STD_SearchString(char *text, const char *pattern);

/* Replace the # in the file name with the current language letter. */
void Ov020_MakeQuizPath(char *path, int file) {
    char *mark;

    STD_CopyString(path, gOv020_QuizFiles[file]);
    mark = STD_SearchString(path, gOv020_LanguageMark);
    *mark = gOv020_LanguageLetters[gSave.language];
}
