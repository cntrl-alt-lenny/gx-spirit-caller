typedef struct {
    void **object;
    unsigned int state;
    char pad[0x28];
    int active;
    unsigned long long tick;
} State;
extern State *data_0219db98;
extern int func_02045230(void);
extern void func_02047978(void);
extern void func_02048040(int, int);
extern int func_02055f78(void **a0);
extern unsigned long long func_02092fc8(void);
extern unsigned long long _ll_udiv(unsigned long long, unsigned int, int);

void func_020480b0(void) {
    unsigned long long diff;
    if (data_0219db98 == 0) return;
    if (func_02045230() != 0) return;
    switch (data_0219db98->state) {
    case 1:
        func_02047978();
        break;
    case 2:
    case 3:
    case 4:
        if (data_0219db98->object != 0 && *data_0219db98->object != 0)
            func_02055f78(data_0219db98->object);
        if (data_0219db98->active != 0) {
            diff = (func_02092fc8() - data_0219db98->tick) << 6;
            if (_ll_udiv(diff, 0x82ea, 0) > 0xea60) {
                func_02048040(6, -0xee8e);
                data_0219db98->active = 0;
            }
        }
        break;
    case 0:
    case 5:
        break;
    }
}
