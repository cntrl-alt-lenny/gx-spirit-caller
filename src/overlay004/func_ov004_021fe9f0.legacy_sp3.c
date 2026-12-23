typedef struct {
    unsigned short total;
    unsigned char unk2;
    unsigned char count;
    char *items[1];
} List;

extern List *func_ov004_021fea30(int count);

List *func_ov004_021fe9f0(int count, char *base, int stride) {
    List *list = func_ov004_021fea30(count);
    int i;

    for (i = 0; i < count; i++) {
        list->items[i] = base;
        base += stride;
    }
    list->count = count;
    return list;
}
