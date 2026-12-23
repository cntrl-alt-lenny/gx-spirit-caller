typedef struct {
    int cur;
    int end;
    int base;
} Data021a08e4;

extern Data021a08e4 data_021a0804;

void NNS_GfdResetFrmPlttVramState(void) {
    data_021a0804.cur = 0;
    data_021a0804.end = data_021a0804.base;
}
