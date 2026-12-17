typedef struct TextState TextState;
typedef void (*DrawGlyph)(TextState *, int, int, int, int, int);

struct TextState {
    unsigned int width, height;
    int x, y, advance;
    unsigned int line;
    int space;
    unsigned int mode:8; unsigned int modeRest:24;
    unsigned int cursor:9; unsigned int flags0:13; unsigned int overflow:1; unsigned int stopLine:1; unsigned int customSpace:1; unsigned int flags1:7;
    unsigned int margin:8; unsigned int padX:4; unsigned int padY:4; unsigned int fixed:1; unsigned int color:4; unsigned int flags2:11;
    signed char *end;
};

typedef struct FontInfo { unsigned char *widths; unsigned int data; } FontInfo;
typedef struct FontData { unsigned int a[2]; unsigned int color; unsigned int b[31]; FontInfo fonts[5]; } FontData;

extern FontData data_02102c7c;
extern int func_02004684(signed char *p);

/* Wrap to the next line, then draw there or stop. A plain `if (stopLine) break;`
   compiles to the opposite branch order, so the jump to drawGlyph is needed. */
#define NEW_LINE() x = ctx->margin; y += line; if (!ctx->stopLine) goto drawGlyph; break
#define SKIP_CHAR(p) do { p += 2; } while (*p == '@')

void func_020048c0(TextState *ctx, signed char *text, int arg, int baseX, int y, int size, DrawGlyph draw) {
    int x;
    int line;
    int advance, one;
    unsigned int padX, padY;
    unsigned char *widths;
    int ch, step, code;
    int right;
    signed char *next, *scan;

    x = ctx->mode != 255 ? ctx->cursor : 0;
    one = ctx->mode != 255;
    advance = ctx->advance != 0 ? ctx->advance : size;
    line = ctx->line != 0 ? ctx->line : size;
    padX = ctx->padX;
    padY = ctx->padY;
    switch (size) {
    case 8: widths = data_02102c7c.fonts[0].widths; break;
    case 10: widths = data_02102c7c.fonts[1].widths; break;
    case 12: widths = data_02102c7c.fonts[2].widths; break;
    case 14: widths = data_02102c7c.fonts[3].widths; break;
    case 16: widths = data_02102c7c.fonts[4].widths; break;
    }
    ctx->end = 0;
    ctx->overflow = 0;
    while ((ch = *text) != 0) {
        switch (ch) {
        case 10:
            x = ctx->margin;
            y += line;
            text++;
            if (!ctx->stopLine) continue;
            goto done;
        case 32:
            if (x > ctx->margin) {
                x += ctx->customSpace ? ctx->space : (ctx->advance ? ctx->advance : size >> 1);
                if (baseX + x + padX > ctx->width * 8) {
                    x = ctx->margin;
                    y += line;
                    if (ctx->stopLine) goto done;
                }
            }
            text++;
            continue;
        case 64:
            ch = *++text;
            if (ch >= '0' && ch <= '9') {
                int color = (15 - (ch - '0')) & 15;
                data_02102c7c.color = color;
                text++;
                ctx->color = color;
                continue;
            }
            break;
        case 9: ctx->margin = x & 255; text++; continue;
        case 13: ctx->margin = 0; text++; continue;
        default: break;
        }
        if (ch >= 0) {
            code = (unsigned char)ch;
            if (ctx->fixed) step = advance >> 1;
            else step = (widths[code >> 1] >> ((code & 1) * 4)) & 15;
            next = text + 1;
            if (baseX + x + step + padX > ctx->width * 8) {
                NEW_LINE();
            }
        } else {
            code = ((unsigned char)ch << 8) | (unsigned char)text[1];
            step = advance;
            next = text + 2;
            right = baseX + x;
            if (size + right + padX > ctx->width * 8) {
                NEW_LINE();
            } else if (x + size + size + baseX + padX > ctx->width * 8) {
                scan = text;
                SKIP_CHAR(scan);
                if (func_02004684(scan)) {
                    NEW_LINE();
                } else if (code == 0x8169 || code == 0x8175) {
                    NEW_LINE();
                }
            } else if (right + size * 3 + padX > ctx->width * 8) {
                scan = text;
                if (code == 0x8169 || code == 0x8175) {
                    SKIP_CHAR(scan);
                    if (*scan != 0) {
                        SKIP_CHAR(scan);
                        if (func_02004684(scan)) {
                            NEW_LINE();
                        }
                    }
                } else {
                    SKIP_CHAR(scan);
                    if (func_02004684(scan)) {
                        SKIP_CHAR(scan);
                        if (func_02004684(scan)) {
                            NEW_LINE();
                        }
                    }
                }
            } else if (right + size * 4 + padX > ctx->width * 8) {
                scan = text;
                if (code == 0x8169 || code == 0x8175) {
                    SKIP_CHAR(scan);
                    if (*scan != 0) {
                        SKIP_CHAR(scan);
                        if (func_02004684(scan)) {
                            SKIP_CHAR(scan);
                            if (func_02004684(scan)) {
                                NEW_LINE();
                            }
                        }
                    }
                }
            }
        }
drawGlyph:
        if (y + line + padY > ctx->height * 8) {
            ctx->overflow = 1;
            break;
        }
        draw(ctx, code, arg, baseX + x, y, size);
        x += step;
        text = next;
        if (one) break;
    }
done:
    ctx->end = text;
    ctx->x = baseX + x;
    ctx->y = y;
}
