extern char *gDwcControl;
extern void *func_02046888(int key);
extern unsigned char func_02046858(void *);
extern void *func_020467e4(int i);

void *func_02046770(int id, int count) {
    unsigned char i;
    for (i = 0; i < count; i++) {
        if (id == *(int *)(gDwcControl + i * 4 + 0x448)) {
            break;
        }
    }
    if (i >= count) {
        return 0;
    }
    return func_020467e4(func_02046858(func_02046888(*(unsigned char *)(gDwcControl + i + 0x624))));
}
