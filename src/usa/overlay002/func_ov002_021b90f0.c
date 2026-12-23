typedef struct {
    int value;
} Word;

void func_ov002_021b90f0(Word *a, Word *b) {
    Word temp = *a;
    *a = *b;
    *b = temp;
}
