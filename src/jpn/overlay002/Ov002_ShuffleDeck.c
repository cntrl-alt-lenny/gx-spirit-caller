extern int data_ov002_022cf09c[];
extern char data_ov002_022cf08c[];
extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_SwapCardWords(int *a, int *b);

void Ov002_ShuffleDeck(int side) {
    int *arr;
    int idx = (side & 1) * 0x868;
    int count = *(int *)((char *)data_ov002_022cf09c + idx);
    int i = count - 1;
    if (i < 0) return;
    arr = (int *)(data_ov002_022cf08c + idx + 0x260);
    do {
        int j = Ov002_Random(i + 1);
        Ov002_SwapCardWords(&arr[i], &arr[j]);
        i--;
    } while (i >= 0);
}
