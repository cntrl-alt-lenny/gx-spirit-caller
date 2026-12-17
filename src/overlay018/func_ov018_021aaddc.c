typedef struct {
    short left, top, right, bottom;
} Rect;

typedef struct {
    unsigned int page : 3;
} Sys;

typedef struct {
    int kind;
    int selection;
    char pad8[0x97c];
    int counter;
    char pad988[0x2c];
    unsigned short flags;
} State;

typedef struct {
    unsigned short b0 : 1;
} Flags;

extern unsigned int data_02104f4c[];
extern State data_ov018_021ad8a8;
extern const unsigned short data_ov018_021ad308[];
extern const unsigned short data_ov018_021ad2fc[];
extern const unsigned short data_ov018_021ad2f0[];
extern const unsigned short data_ov018_021ad2e4[];
extern unsigned int func_02006164(void);
extern void func_0200612c(int *out_a, int *out_b);
extern int func_02037208(int a0, int r1, int r2, int r3);

static inline int getPage(void) {
    return ((Sys *)&data_02104f4c[1])->page;
}

static inline void rect(Rect *r, int width, int y, int height) {
    r->left = 128 - (width >> 1);
    r->top = y;
    r->right = r->left + width;
    r->bottom = r->top + height;
}

void func_ov018_021aaddc(void) {
    Rect boxes[2];
    int x, y;
    State *state = &data_ov018_021ad8a8;
    Rect *r;
    int i;

    if (!func_02006164()) return;
    func_0200612c(&x, &y);
    if (!((Flags *)&state->flags)->b0) {
        r = &boxes[0];
        if (state->selection == 0)
            rect(r, data_ov018_021ad308[getPage()], 78, 20);
        else
            rect(r, data_ov018_021ad2fc[getPage()], 80, 17);
        r = &boxes[1];
        if (state->selection == 1)
            rect(r, data_ov018_021ad2f0[getPage()], 126, 20);
        else
            rect(r, data_ov018_021ad2e4[getPage()], 128, 17);
    } else {
        int width = data_ov018_021ad2f0[getPage()];
        r = &boxes[1];
        rect(r, width, 78, 20);
        state->selection = 1;
        boxes[0].left = -1;
        boxes[0].top = -1;
        boxes[0].right = -1;
        boxes[0].bottom = -1;
    }

    for (i = 0, r = boxes; i < 2; i++, r++) {
        if (x >= r->left && x <= r->right && y >= r->top && y <= r->bottom) {
            if (state->selection == i) {
                func_02037208(151, -1, 0, 1);
                state->flags |= 2;
                state->counter = 0;
                return;
            } else {
                func_02037208(56, -1, 0, 1);
                state->selection = i;
                state->counter = 0;
                return;
            }
        }
    }
}
