#include "../game/ov002_duel.h"

void Ov002_SwapCardWords(Ov002CardWord *a, Ov002CardWord *b) {
    Ov002CardWord temp = *a;
    *a = *b;
    *b = temp;
}
