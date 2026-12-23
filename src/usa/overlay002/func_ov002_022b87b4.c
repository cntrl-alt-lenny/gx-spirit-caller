typedef struct { int pad[4]; int tick; } Context;
typedef struct { short id; unsigned char a, b, c, d; unsigned short flags; } Entry;
extern int func_ov002_022b9278(int unused, int arg1, int arg2, int arg3, int arg4);
extern int func_020a9698(char *, const char *, ...);
extern char *func_020aae1c(char *dst, const char *src);
extern int data_ov002_022ccb28[], data_ov002_022ccb34[], data_ov002_022ccb44[];
extern char data_ov002_022ccf20[];
extern char data_ov002_022ccf24[];
extern char data_ov002_022ccf28[];
extern char data_ov002_022ccf30[];
extern char data_ov002_022ccf34[];
extern char data_ov002_022ccf38[];
extern char data_ov002_022ccf40[];
extern char data_ov002_022ccf44[];
extern char data_ov002_022ccf48[];
extern char data_ov002_022ccf50[];
extern char data_ov002_022ccf54[];
extern char data_ov002_022ccf5c[];
int func_ov002_022b87b4(Context *ctx, int id, int active, int side, char *out, int arg6, int slotOrForced)
{
    char buf[8];
    Entry *entry;
    int result = -1;
    int count;
    int frame;
    entry = (Entry *)func_ov002_022b9278((int)ctx, id, 1, arg6, slotOrForced);
    /* Once the lookup is complete the slot argument holds the override flag. */
    if (active == 0 && (entry->flags & 1)) slotOrForced = 1;
    else slotOrForced = 0;
    if (active != 0 || slotOrForced != 0) {
        if (side != 0) {
            int flags = entry->flags;
            if (flags & 4) {
                if (ctx->tick % 40 == 0) {
                    func_020a9698(buf, data_ov002_022ccf20);
                    result = 256;
                }
            } else if (flags & 16) {
                if (ctx->tick % 40 == 0) {
                    func_020a9698(buf, data_ov002_022ccf24);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->a;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case 0x12ac:
                        if (ctx->tick % 30 == 0) frame = data_ov002_022ccb28[ctx->tick / 30 % 3];
                        break;
                    case 0x161c:
                        if (ctx->tick % 10 == 0) frame = data_ov002_022ccb28[ctx->tick / 10 % 3];
                        break;
                    case 0x179c: case 0x18f1: case 0x18f4:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccb28[ctx->tick / 20 % 3];
                        break;
                    case 0x13e7:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccb34[ctx->tick / 20 % 4];
                        break;
                    default:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccb44[ctx->tick / 20 % 4];
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & 2)) frame = 0;
                        func_020a9698(buf, data_ov002_022ccf28, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) func_020aae1c(buf, data_ov002_022ccf30);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = ctx->tick / 40 % count;
                    if (slotOrForced != 0 && (flags & 2)) frame = 0;
                    func_020a9698(buf, data_ov002_022ccf28, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) func_020aae1c(buf, data_ov002_022ccf30);
                    result = 0;
                }
            }
        } else {
            int flags = entry->flags;
            if (flags & 4) {
                if (ctx->tick % 40 == 0) {
                    func_020a9698(buf, data_ov002_022ccf20);
                    result = 257;
                }
            } else if (flags & 32) {
                if (ctx->tick % 40 == 0) {
                    func_020a9698(buf, data_ov002_022ccf34);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->b;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case 0x12ac:
                        if (ctx->tick % 30 == 0) frame = data_ov002_022ccb28[ctx->tick / 30 % 3];
                        break;
                    case 0x161c:
                        if (ctx->tick % 10 == 0) frame = data_ov002_022ccb28[ctx->tick / 10 % 3];
                        break;
                    case 0x179c: case 0x18f1: case 0x18f4:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccb28[ctx->tick / 20 % 3];
                        break;
                    case 0x13e7:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccb34[ctx->tick / 20 % 4];
                        break;
                    default:
                        if (ctx->tick % 20 == 0) frame = data_ov002_022ccb44[ctx->tick / 20 % 4];
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & 2)) frame = 0;
                        func_020a9698(buf, data_ov002_022ccf38, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) func_020aae1c(buf, data_ov002_022ccf30);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = ctx->tick / 40 % count;
                    if (slotOrForced != 0 && (flags & 2)) frame = 0;
                    func_020a9698(buf, data_ov002_022ccf38, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) func_020aae1c(buf, data_ov002_022ccf30);
                    result = 0;
                }
            }
        }
    } else {
        if (side != 0) {
            if (entry->flags & 8) {
                if (ctx->tick % 40 == 0) {
                    func_020a9698(buf, data_ov002_022ccf40);
                    result = 256;
                }
            } else if (entry->flags & 64) {
                if (ctx->tick % 40 == 0) {
                    func_020a9698(buf, data_ov002_022ccf44);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->c;
                if (count == 3) {
                    if (ctx->tick % 20 == 0) {
                        func_020a9698(buf, data_ov002_022ccf48, data_ov002_022ccb44[ctx->tick / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = ctx->tick / 40 % count;
                    func_020a9698(buf, data_ov002_022ccf48, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        } else {
            if (entry->flags & 8) {
                if (ctx->tick % 40 == 0) {
                    func_020a9698(buf, data_ov002_022ccf40);
                    result = 257;
                }
            } else if (entry->flags & 128) {
                if (ctx->tick % 40 == 0) {
                    func_020a9698(buf, data_ov002_022ccf50);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->d;
                if (count == 3) {
                    if (ctx->tick % 20 == 0) {
                        func_020a9698(buf, data_ov002_022ccf54, data_ov002_022ccb44[ctx->tick / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = ctx->tick / 40 % count;
                    func_020a9698(buf, data_ov002_022ccf54, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        }
    }
    if (result >= 0) func_020a9698(out, data_ov002_022ccf5c, entry->id, buf);
    return result;
}
