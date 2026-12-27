typedef void (*Handler)(int, int, int);
typedef void (*WideHandler)(int, int, int, int, int, int);
typedef struct {
    char pad0[0x24];
    int state;
    int old_state;
    unsigned char selection;
    char pad2d[0x37];
    int current;
    char pad68[0x18];
    Handler handler;
    int handler_arg;
    WideHandler wide_handler;
    int wide_arg;
    char pad90[0x2d1];
    unsigned char count;
    char pad362[7];
    volatile unsigned char mode;
    char pad36a[0xde];
    int entries[41];
    int flag;
    char pad4f0[0x12c];
    unsigned char values[32];
    int mask;
} Context;
extern Context *gDwcControl;
extern int func_020465b0(unsigned char *arr, int count);
extern void Dwc_SetSessionState(int arg);
extern void func_0204f958(void);
extern void func_0204ff98(void);
void func_020461ac(int a, int b, int c, int d, int e) {
    int i;
    if (a == 0 && b != 0) {
        if (gDwcControl->flag == 0) {
            func_0204ff98();
            Dwc_SetSessionState(3);
        }
    } else if (a == 0) {
        Dwc_SetSessionState(6);
        for (i = 0; i <= gDwcControl->count; i++) {
            if (gDwcControl->current == gDwcControl->entries[i]) {
                gDwcControl->selection = gDwcControl->values[i];
                break;
            }
        }
    }
    gDwcControl->mask = func_020465b0(gDwcControl->values, gDwcControl->count + 1);
    func_0204f958();
    if (gDwcControl->mode == 2 || gDwcControl->mode == 3) {
        gDwcControl->wide_handler(a, b, c, d, e, gDwcControl->wide_arg);
    } else {
        gDwcControl->handler(a, b, gDwcControl->handler_arg);
    }
    if (a != 0 && gDwcControl != 0 && gDwcControl->state == 5) {
        Dwc_SetSessionState(3);
    }
}

