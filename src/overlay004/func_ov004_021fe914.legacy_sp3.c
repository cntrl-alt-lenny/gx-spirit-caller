typedef struct {
    unsigned short total;
    unsigned char unk2;
    unsigned char count;
    char *items[1];
} List;

extern int func_0208bd88(int numer, int denom);
extern unsigned int func_020905dc(unsigned int mask);
extern unsigned int func_02090624(unsigned int mask);

char *func_ov004_021fe914(List *list) {
    char *item = 0;
    unsigned int irq = func_020905dc(1);

    if (list->unk2 != list->count) {
        list->count = func_0208bd88(list->count + list->total - 1, list->total);
        item = list->items[list->count];
    }
    func_02090624(irq);
    return item;
}
