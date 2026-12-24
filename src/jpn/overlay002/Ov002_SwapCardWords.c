typedef struct {
    int value;
} Word;

void Ov002_SwapCardWords(Word *a, Word *b) {
    Word temp = *a;
    *a = *b;
    *b = temp;
}
