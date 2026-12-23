struct Self { unsigned short id; unsigned short side:1; };
extern char data_ov002_022ce1a8[];
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021afac0(void);
extern int func_ov002_021d7c1c(struct Self *, int, int *);
extern int func_ov002_021d8198();
extern int func_ov002_021e277c(int);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int);
int func_ov002_0222803c(struct Self *self) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 128:
        if (func_ov002_022535a4(self->side, self->id, 0) == 0) {
            func_ov002_021ae320(self->side, 0x15);
            return 120;
        } else {
            func_ov002_021ae320(self->side, 0x37);
            return 126;
        }
    case 126:
        func_ov002_021af8f0(self->side, 6, self->id, 0);
        return 125;
    case 125:
        switch (func_ov002_021afac0()) {
        case 13: func_ov002_021d8198(self->side, func_ov002_021afa94()); break;
        case 14: func_ov002_021d7c1c(self, self->side, func_ov002_021afa94()); break;
        }
        return 100;
    case 120:
        func_ov002_0226af64(1 - self->side);
        return 100;
    case 100:
        func_ov002_021e277c(self->side);
        return 0;
    }
    return 0;
}

