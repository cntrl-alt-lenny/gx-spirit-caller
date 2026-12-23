typedef struct {
    char pad[0x3c];
    int f3c, f40, f44, f48, f4c;
} Ctx_021b299c;
typedef struct { char pad[0x52]; unsigned short held, pressed, pad56, repeat; } Input;
typedef struct { short id; char pad[0x16]; } Entry;
extern Input data_02104acc;
extern Entry data_020c95b4[];
extern char data_ov007_0223342c[];
extern int func_020221f8(int idx);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_ov007_021b289c(Ctx_021b299c *self);
extern int func_ov007_021b2a74(char *a0, int a1);
/* The original caller supplies two arguments; the callee forwards r1. */
extern int func_ov007_021b2b44(char *a0, int a1);
extern int func_ov007_021b2b58(char *a0, int a1, int a2, int a3, int a4);
extern int func_ov007_021b2bf8(int ctx, int idx1, int idx2);
int func_ov007_021b2594(Ctx_021b299c *self) {
    int selection;
    int changed = 0;
    selection = changed;
    unsigned int pressed = data_02104acc.pressed;
    unsigned int held = data_02104acc.held;
    unsigned int repeat = data_02104acc.repeat;
    if (pressed & 2) {
        func_020221e0(0, func_020221f8(0) | 0x8000);
        return 1;
    }
    if (pressed & 1) {
        func_ov007_021b2b58(data_ov007_0223342c, self->f3c, self->f40, self->f44, self->f48);
        func_020371b8(func_ov007_021b2bf8((int)data_ov007_0223342c, self->f3c, self->f40), -1, 0, 1);
    } else if (pressed & 0x400) {
        self->f44++;
        if (self->f44 >= 3) self->f44 = 0;
        func_ov007_021b2b44(data_ov007_0223342c, self->f44);
        changed = 1;
    } else if (pressed & 0x800) {
        self->f48 = 1 - self->f48;
        changed = 1;
    } else if ((held & 4) && (repeat & 0x30)) {
        Entry *entry = data_020c95b4;
        for (;;) { if (entry->id < 0) break; entry++; changed++; }
        if (repeat & 0x20) {
            if (--self->f4c < 0) self->f4c = changed - 1;
        } else if (repeat & 0x10) {
            if (++self->f4c >= changed) self->f4c = 0;
        }
        changed = 1;
        selection = 1;
    } else if (repeat & 0xf0) {
        if (repeat & 0x20) {
            if (--self->f3c < 0) self->f3c = 0x12;
        } else if (repeat & 0x10) {
            if (++self->f3c >= 0x13) self->f3c = 0;
        } else if (repeat & 0x40) {
            if (--self->f40 < 0) self->f40 = 2;
        } else if (repeat & 0x80) {
            if (++self->f40 >= 3) self->f40 = 0;
        }
        changed = 1;
    }
    if (changed) func_ov007_021b289c(self);
    if (selection) func_ov007_021b2a74(data_ov007_0223342c, data_020c95b4[self->f4c].id);
    return 0;
}





