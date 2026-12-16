typedef struct { int pad[4]; int tick; } Context;
typedef struct { short id; unsigned char a, b, c, d; unsigned short flags; } Entry;
extern int func_ov002_022b9388(int unused, int arg1, int arg2, int arg3, int arg4);
extern long long func_020b3870(int numerator, int denominator);
extern int func_020a978c(char *, const char *, ...);
extern char *func_020aaf10(char *dst, const char *src);
extern int data_ov002_022ccc1c[], data_ov002_022ccc28[], data_ov002_022ccc38[];
extern char data_ov002_022cd014[];
extern char data_ov002_022cd018[];
extern char data_ov002_022cd01c[];
extern char data_ov002_022cd024[];
extern char data_ov002_022cd028[];
extern char data_ov002_022cd02c[];
extern char data_ov002_022cd034[];
extern char data_ov002_022cd038[];
extern char data_ov002_022cd03c[];
extern char data_ov002_022cd044[];
extern char data_ov002_022cd048[];
extern char data_ov002_022cd050[];
int func_ov002_022b88c4(Context *ctx, int id, int active, int side, char *out, int arg6, int slotOrForced)
{
    char buf[8];
    Entry *entry;
    int result = -1;
    int count;
    int frame;
    entry = (Entry *)func_ov002_022b9388((int)ctx, id, 1, arg6, slotOrForced);
    /* Once the lookup is complete the slot argument holds the override flag. */
    if (active == 0 && (entry->flags & 1)) slotOrForced = 1;
    else slotOrForced = 0;
    if (active != 0 || slotOrForced != 0) {
        if (side != 0) {
            int flags = entry->flags;
            if (flags & 4) {
                if (ctx->tick % 40 == 0) {
                    func_020a978c(buf, data_ov002_022cd014);
                    result = 256;
                }
            } else if (flags & 16) {
                if (ctx->tick % 40 == 0) {
                    func_020a978c(buf, data_ov002_022cd018);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->a;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case 0x12ac:
                        if (ctx->tick % 30 == 0) frame = data_ov002_022ccc1c[ctx->tick / 30 % 3];
                        break;
                    case 0x161c:
                        if (ctx->tick % 10 == 0) frame = data_ov002_022ccc1c[ctx->tick / 10 % 3];
                        break;
                    case 0x179c: case 0x18f1: case 0x18f4:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccc1c[ctx->tick / 20 % 3];
                        break;
                    case 0x13e7:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccc28[ctx->tick / 20 % 4];
                        break;
                    default:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccc38[ctx->tick / 20 % 4];
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & 2)) frame = 0;
                        func_020a978c(buf, data_ov002_022cd01c, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) func_020aaf10(buf, data_ov002_022cd024);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = (int)(func_020b3870(ctx->tick / 40, count) >> 32);
                    if (slotOrForced != 0 && (flags & 2)) frame = 0;
                    func_020a978c(buf, data_ov002_022cd01c, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) func_020aaf10(buf, data_ov002_022cd024);
                    result = 0;
                }
            }
        } else {
            int flags = entry->flags;
            if (flags & 4) {
                if (ctx->tick % 40 == 0) {
                    func_020a978c(buf, data_ov002_022cd014);
                    result = 257;
                }
            } else if (flags & 32) {
                if (ctx->tick % 40 == 0) {
                    func_020a978c(buf, data_ov002_022cd028);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->b;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case 0x12ac:
                        if (ctx->tick % 30 == 0) frame = data_ov002_022ccc1c[ctx->tick / 30 % 3];
                        break;
                    case 0x161c:
                        if (ctx->tick % 10 == 0) frame = data_ov002_022ccc1c[ctx->tick / 10 % 3];
                        break;
                    case 0x179c: case 0x18f1: case 0x18f4:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccc1c[ctx->tick / 20 % 3];
                        break;
                    case 0x13e7:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccc28[ctx->tick / 20 % 4];
                        break;
                    default:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccc38[ctx->tick / 20 % 4];
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & 2)) frame = 0;
                        func_020a978c(buf, data_ov002_022cd02c, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) func_020aaf10(buf, data_ov002_022cd024);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = (int)(func_020b3870(ctx->tick / 40, count) >> 32);
                    if (slotOrForced != 0 && (flags & 2)) frame = 0;
                    func_020a978c(buf, data_ov002_022cd02c, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) func_020aaf10(buf, data_ov002_022cd024);
                    result = 0;
                }
            }
        }
    } else {
        if (side != 0) {
            if (entry->flags & 8) {
                if (ctx->tick % 40 == 0) {
                    func_020a978c(buf, data_ov002_022cd034);
                    result = 256;
                }
            } else if (entry->flags & 64) {
                if (ctx->tick % 40 == 0) {
                    func_020a978c(buf, data_ov002_022cd038);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->c;
                if (count == 3) {
                    if (ctx->tick % 20 == 0) {
                        func_020a978c(buf, data_ov002_022cd03c, data_ov002_022ccc38[ctx->tick / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = (int)(func_020b3870(ctx->tick / 40, count) >> 32);
                    func_020a978c(buf, data_ov002_022cd03c, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        } else {
            if (entry->flags & 8) {
                if (ctx->tick % 40 == 0) {
                    func_020a978c(buf, data_ov002_022cd034);
                    result = 257;
                }
            } else if (entry->flags & 128) {
                if (ctx->tick % 40 == 0) {
                    func_020a978c(buf, data_ov002_022cd044);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->d;
                if (count == 3) {
                    if (ctx->tick % 20 == 0) {
                        func_020a978c(buf, data_ov002_022cd048, data_ov002_022ccc38[ctx->tick / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = (int)(func_020b3870(ctx->tick / 40, count) >> 32);
                    func_020a978c(buf, data_ov002_022cd048, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        }
    }
    if (result >= 0) func_020a978c(out, data_ov002_022cd050, entry->id, buf);
    return result;
}
