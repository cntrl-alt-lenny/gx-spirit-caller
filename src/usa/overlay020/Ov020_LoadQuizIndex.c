#include "../game/ov020_core.h"

extern void *func_02006bf0(void *path, int align, int flags);   /* loads a file into new memory */

/* Loads the file that says where each text of the quiz is. */
void Ov020_LoadQuizIndex(int **index) {
    char path[0x40];

    Ov020_MakeQuizPath(path, QUIZ_FILE_INDEX);
    *index = func_02006bf0(path, 4, 0);
}
