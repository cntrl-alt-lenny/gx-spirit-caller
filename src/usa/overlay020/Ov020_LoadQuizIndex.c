#include "../game/scene2d.h"
#include "../game/ov020_core.h"

/* File_Load  loads a file into new memory */

/* Loads the file that says where each text of the quiz is. */
void Ov020_LoadQuizIndex(int **index) {
    char path[0x40];

    Ov020_MakeQuizPath(path, QUIZ_FILE_INDEX);
    *index = File_Load(path, 4, 0);
}
