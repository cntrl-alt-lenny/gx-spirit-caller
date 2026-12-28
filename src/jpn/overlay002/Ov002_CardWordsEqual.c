#include "../game/ov002_duel.h"

/* Compare the whole word, including its flags and copy number. */
int Ov002_CardWordsEqual(Ov002CardWord *a, Ov002CardWord *b) {
    return a->raw == b->raw;
}
