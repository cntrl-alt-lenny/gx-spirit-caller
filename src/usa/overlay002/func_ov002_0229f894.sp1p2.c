typedef unsigned int u32;
typedef unsigned short u16;

typedef struct { int f0, f4, f8, fc, f10, f14, f18, f1c; } Button;

typedef struct {
    int f0, f4;
    char pad8[0xc];
    unsigned char shown;
    char pad15[0x17];
    int top;
} ScrollBar;

typedef struct {
    int active, mode;
    u32 bits;                 /* meaning depends on the mode */
    int mask;
    u32 choice;
    int selection, invalid, cancel, index, count, scroll, f2c, row, f34, fade, f3c, f40, closing, f48;
    int total, f50, f54;
    char pad58[0x3c];
    char work[0x100];
    int options;
    Button buttons[3];
    char pad1f8[0x10];
    ScrollBar bar;
} Menu;

typedef struct {
    void *task;
    int f4, src, dst;
    short size;
    u16 f12;
    u16 kind:4, bit4:1, rest:11;
    u16 f16;
    u32 a:7, b:7, layer:3, r:15;
    char tail[0xc];
} LoadRequest;

typedef struct { u16 id:13, rest:3; u16 extra; } Card;

typedef struct {
    u16 f0;
    u16 flag0:1, field:5, :10;
    int pad4[6];
    int slots[3];
    int pad28[4];
    int f38, a, pad40, b;
} DuelPanel;

extern DuelPanel data_ov002_022d19bc;
extern struct { char pad[0xd00]; int fd00, fd04; char padd08[0x3c]; int result; } data_ov002_022d008c;
extern struct { char pad[0xd0]; int state, busy, padd8, delay; } data_ov002_022d0e4c;
extern Card data_ov002_022d0170[];
extern int data_ov002_022d0d84;
extern char data_ov002_022cbb2c[];
extern struct { int mode, player; } data_ov002_022cd65c;
extern int data_ov002_022cd664[];
extern struct { char pad[0xe64]; u32 bit0:1, flag:1, rest:30; } data_02103fcc;
extern struct { char pad[0x68]; u16 a, b, c; } data_02104dcc;
extern struct { char pad[0xa54]; int a, pad2, b, c; } data_02104e6c;

extern void *func_02006bf0(void *name, int align, int flags);
extern void Task_Invoke(void *task);
extern int func_02011730(void);
extern int func_0201d428(LoadRequest *request);
extern int func_0201e564(LoadRequest *request);
extern int func_02034734(void);
extern void func_0208c7c8(unsigned int);
extern int func_0208dd64(void);
extern int func_0208deac(void);
extern int func_0208dfb8(void);
extern void func_02094410(int value, void *dest, int size);
extern int func_ov002_021afae4(void);
extern void func_ov002_0229ef78(Button *button, int x, int y, int label, int tiles, int value);
extern void func_ov002_022a03a0(Menu *self, int height);
extern void func_ov002_022a0544(Menu *self);
extern void func_ov002_022a06e4(Menu *self);
extern void func_ov002_022a085c(Menu *self);
extern void func_ov002_022a09b4(Menu *self);
extern int func_ov002_022a0b0c(Menu *self);
extern void func_ov002_022a0c00(Menu *self, int count);
extern void func_ov002_022a0d50(Menu *self, u32 text);
extern void func_ov002_022a0fec(Menu *self, int index);
extern int func_ov002_022a1760(Menu *self);
extern void func_ov002_022ae884(DuelPanel *panel, u16 value);
extern void func_ov002_022b1434(Menu *self);

/* Registers of the second screen. */
#define REG_SUB_DISPCNT  (*(volatile u32 *)0x04001000)
#define REG_SUB_BG2CNT   (*(volatile u16 *)0x0400100c)
#define REG_SUB_BG3CNT   (*(volatile u16 *)0x0400100e)
#define REG_SUB_BG2OFS   (*(volatile u32 *)0x04001018)
#define REG_SUB_BG3OFS   (*(volatile u32 *)0x0400101c)
#define REG_SUB_WIN1H    (*(volatile u16 *)0x04001042)
#define REG_SUB_WIN1V    (*(volatile u16 *)0x04001046)
#define REG_SUB_WININ    (*(volatile u16 *)0x04001048)
#define REG_SUB_WINOUT   (*(volatile u16 *)0x0400104a)

/* Opens the duel's message window: `text` is a string or its number, `mode`
 * picks the layout and the buttons. */
void func_ov002_0229f894(Menu *self, int mode, u32 text, u32 bits) {
    int i, x;
    LoadRequest request;

    if (mode == 2) {
        int side = (data_ov002_022d19bc.f38 == 2) - (data_ov002_022d19bc.f38 == 3);
        if ((side < 0 && bits < 3) || (side <= 0 && bits < 2)) {
            data_ov002_022d008c.result = 0;
            return;
        }
    }
    self->active = 1;
    self->mode = mode;
    self->bits = bits;
    self->choice = 0;
    self->fade = 0;
    self->closing = 0;
    self->f40 = 0;
    self->index = 0;
    self->selection = -1;
    self->count = 0;
    self->scroll = 0;
    self->total = 0;
    self->mask = 0;
    self->f50 = 0;
    self->f54 = 0;
    self->bar.f0 = 0;
    self->bar.f4 = -1;
    self->bar.shown = 0;
    self->bar.top = 0;
    {
        int busy = data_ov002_022d0e4c.busy;
        if (busy < 16) busy = 16;
        data_ov002_022d0e4c.busy = busy;
    }
    func_0208c7c8(0);
    REG_SUB_BG2OFS = 0;
    REG_SUB_BG2CNT &= ~3;
    if (self->mode < 0 || self->mode == 11) REG_SUB_BG2CNT = (REG_SUB_BG2CNT & 0x43) | 0x1e10;
    else REG_SUB_BG2CNT = (REG_SUB_BG2CNT & 0x43) | 0x1e90;
    func_02094410(0, (void *)func_0208dd64(), 0x40);
    func_02094410(0, (void *)func_0208dfb8(), 0x800);
    REG_SUB_BG3OFS = 0;
    REG_SUB_BG3CNT &= ~3;
    REG_SUB_BG3CNT = (REG_SUB_BG3CNT & 0x43) | 0x1f90;
    func_02094410(0, (void *)func_0208deac(), 0x800);
    func_ov002_022a0d50(self, text);
    self->f48 = 1;
    self->options = 0;
    self->cancel = -1;

    switch (self->mode) {
    case 0:
    case 13:
        func_ov002_022a03a0(self, self->row + 4);
        func_ov002_0229ef78(&self->buttons[0], 14, self->row, 0, 0xa040, 1);
        self->options = 1;
        self->selection = 0;
        break;
    case 1:
    case 2:
        func_ov002_022a03a0(self, self->row + 4);
        func_ov002_0229ef78(&self->buttons[0], 10, self->row, (self->mode == 2) + 2, 0xa040, 1);
        func_ov002_0229ef78(&self->buttons[1], 18, self->row, (self->mode == 2) + 4, 0xac40, 0);
        self->options = 2;
        self->selection = 0;
        self->cancel = 1;
        break;
    case 8:
        func_ov002_022a03a0(self, self->row + 4);
        func_ov002_0229ef78(&self->buttons[0], 10, self->row, 7, 0xa040, 1);
        func_ov002_0229ef78(&self->buttons[1], 18, self->row, 8, 0xac40, 0);
        self->options = 2;
        self->selection = 0;
        break;
    case 7:
        func_ov002_022a03a0(self, self->row + 5);
        func_ov002_0229ef78(&self->buttons[0], 10, self->row, 6, 0xa040, 0);
        func_ov002_0229ef78(&self->buttons[1], 18, self->row, 6, 0xac40, 1);
        self->options = 2;
        self->selection = 0;
        self->choice = data_ov002_022d0170[(u16)self->bits].id;
        break;
    case 4:
        func_ov002_022a03a0(self, self->row + 5);
        func_ov002_022a0544(self);
        for (i = 0, x = 4; i < 7; i++, x += 4) {
            if ((self->bits >> i) & 1) {
                func_ov002_0229ef78(&self->buttons[self->options], x, self->row, 15, 0, i);
                if (i == data_ov002_022d0d84) self->selection = self->cancel = self->options;
                self->options++;
            }
        }
        break;
    case 12:
        func_0201d428(&request);
        request.task = func_02006bf0(data_ov002_022cbb2c, 4, 0);
        request.src = -1;
        request.dst = 0xa040;
        request.kind = 7;
        request.layer = 7;
        request.size = 0x400;
        request.bit4 = 1;
        func_0201e564(&request);
        Task_Invoke(request.task);
        func_ov002_022a03a0(self, self->row + 4);
        break;
    case 32:
        func_ov002_022a03a0(self, self->row + 1);
        break;
    case 5:
        self->count = 20;
        func_ov002_022a03a0(self, self->row + 10);
        func_ov002_022a06e4(self);
        func_ov002_022a0fec(self, 0);
        func_ov002_0229ef78(&self->buttons[0], 7, self->row + 6, 16, 0xac40, 0);
        func_ov002_0229ef78(&self->buttons[1], 14, self->row + 6, 0, 0xb840, 0);
        func_ov002_0229ef78(&self->buttons[2], 21, self->row + 6, 17, 0xc440, 0);
        self->options = 3;
        self->selection = 1;
        self->f40 = 1;
        break;
    case 6:
        self->count = 6;
        func_ov002_022a03a0(self, self->row + 8);
        func_ov002_022a085c(self);
        func_ov002_022a0fec(self, 0);
        func_ov002_0229ef78(&self->buttons[0], 7, self->row + 4, 16, 0xa040, 0);
        func_ov002_0229ef78(&self->buttons[1], 14, self->row + 4, 0, 0xac40, 0);
        func_ov002_0229ef78(&self->buttons[2], 21, self->row + 4, 17, 0xb840, 0);
        self->options = 3;
        self->selection = 1;
        self->f40 = 1;
        break;
    case 9:
        self->count = 6;
        func_ov002_022a03a0(self, self->row + 7);
        func_ov002_022a09b4(self);
        func_ov002_0229ef78(&self->buttons[0], 7, self->row + 3, 16, 0xa040, 0);
        func_ov002_0229ef78(&self->buttons[1], 14, self->row + 3, 0, 0xac40, 0);
        func_ov002_0229ef78(&self->buttons[2], 21, self->row + 3, 17, 0xb840, 0);
        self->options = 3;
        self->selection = 1;
        self->f40 = 1;
        break;
    case 10:
        self->index = (u16)(self->bits >> 16) & 15;
        func_ov002_022a03a0(self, self->row + 7);
        func_ov002_022a0fec(self, self->index);
        func_ov002_0229ef78(&self->buttons[0], 7, self->row + 3, 16, 0xa040, 0);
        func_ov002_0229ef78(&self->buttons[1], 14, self->row + 3, 0, 0xac40, 0);
        func_ov002_0229ef78(&self->buttons[2], 21, self->row + 3, 17, 0xb840, 0);
        self->options = 3;
        self->selection = 1;
        self->f40 = 1;
        break;
    case 3: {
        int lines;

        self->count = func_ov002_021afae4();
        lines = func_ov002_022a0b0c(self);
        func_ov002_022a03a0(self, self->row + 8 + lines);
        func_ov002_022a0c00(self, lines);
        func_ov002_022a0fec(self, 0);
        func_ov002_0229ef78(&self->buttons[0], 7, self->row + 4 + lines, 16, 0xa040, 0);
        func_ov002_0229ef78(&self->buttons[1], 14, self->row + 4 + lines, 0, 0xac40, 0);
        func_ov002_0229ef78(&self->buttons[2], 21, self->row + 4 + lines, 17, 0xb840, 0);
        self->options = 3;
        self->selection = 1;
        self->f40 = 1;
        break;
    }
    case 11:
        if ((func_02011730() || data_ov002_022d008c.fd04 == 3) && data_ov002_022d008c.fd00 != 1) {
            self->active = 0;
            return;
        }
        if (data_ov002_022cd664[data_ov002_022cd65c.player] == 1 && !data_02103fcc.flag) {
            self->active = 0;
            return;
        }
        REG_SUB_WININ = (REG_SUB_WININ & ~0x3f00) | 0x3f00;
        REG_SUB_WINOUT = (REG_SUB_WINOUT & ~0x3f) | 0x3b;
        REG_SUB_WIN1H = 0x10de;
        REG_SUB_WIN1V = 0x1177;
        {
            u32 windows = (REG_SUB_DISPCNT & 0xe000) >> 13;
            REG_SUB_DISPCNT = (REG_SUB_DISPCNT & ~0xe000) | ((windows | 2) << 13);
        }
        func_ov002_022a03a0(self, 0);
        func_ov002_022b1434(self);
        func_02094410(0, self->work, sizeof(self->work));
        func_ov002_0229ef78(&self->buttons[0], 13, 20, 9, 0xd040, 1);
        self->options = 1;
        self->selection = 0;
        self->bits = 0;
        if (func_02034734() == 2) {
            data_02104e6c.b += data_02104dcc.a;
            data_02104e6c.a += data_02104dcc.b;
            data_02104e6c.c += data_02104dcc.c;
            data_02104dcc.a = 0;
            data_02104dcc.b = 0;
            data_02104dcc.c = 0;
        }
        data_ov002_022d0e4c.delay = 0x708;
        break;
    }
    if (!func_ov002_022a1760(self)) return;
    func_ov002_022ae884(&data_ov002_022d19bc, 1);
    data_ov002_022d0e4c.state = 2;
}
