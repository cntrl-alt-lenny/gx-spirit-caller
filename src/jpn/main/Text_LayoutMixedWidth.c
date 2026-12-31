#include "../game/text.h"

/* Shift_JIS opening brackets: they do not end a line. */
#define SJIS_OPEN_PARENTHESIS 0x8169
#define SJIS_OPEN_CORNER_BRACKET 0x8175

/* Wrap to the next line, then draw there or stop. A direct break
   compiles to the opposite branch order, so the jump to drawGlyph is needed. */
#define NEW_LINE() \
    x = ctx->margin; \
    y += lineHeight; \
    if (!ctx->oneLine) { \
        goto drawGlyph; \
    } \
    break
#define SKIP_CHAR(p) do { p += 2; } while (*p == '@')

/* Draws text of one- and two-byte characters, looking some characters ahead before a line
 * ends. '@' and a digit set the colour, '\t' indents the following lines to here, '\r' ends
 * the indent. */
void Text_LayoutMixedWidth(TextState *ctx, const char *text, char *tiles, int baseX, int y,
                           int size, DrawGlyph draw) {
    int x;
    int lineHeight;
    int advance, oneGlyph;
    unsigned int rightMargin, bottomMargin;
    u8 *widths;
    int ch, step, code;
    int right;
    const char *next, *scan;

    x = ctx->delay != TEXT_INSTANT ? ctx->cursor : 0;
    oneGlyph = ctx->delay != TEXT_INSTANT;
    advance = ctx->advance != 0 ? ctx->advance : size;
    lineHeight = (u32)ctx->lineHeight != 0 ? (u32)ctx->lineHeight : size;
    rightMargin = ctx->marginRight;
    bottomMargin = ctx->marginBottom;
    switch (size) {
    case 8:
        widths = (u8 *)gTextSettings.fonts[0][0];
        break;
    case 10:
        widths = (u8 *)gTextSettings.fonts[1][0];
        break;
    case 12:
        widths = (u8 *)gTextSettings.fonts[2][0];
        break;
    case 14:
        widths = (u8 *)gTextSettings.fonts[3][0];
        break;
    case 16:
        widths = (u8 *)gTextSettings.fonts[4][0];
        break;
    }
    ctx->rest = 0;
    ctx->full = 0;
    while ((ch = *text) != 0) {
        switch (ch) {
        case '\n':
            x = ctx->margin;
            y += lineHeight;
            text++;
            if (!ctx->oneLine) {
                continue;
            }
            goto saveCursor;
        case ' ':
            if (x > ctx->margin) {
                x += ctx->useSpaceWidth ? ctx->space : (ctx->advance ? ctx->advance : size >> 1);
                if (baseX + x + rightMargin > ctx->width * 8) {
                    x = ctx->margin;
                    y += lineHeight;
                    if (ctx->oneLine) {
                        goto saveCursor;
                    }
                }
            }
            text++;
            continue;
        case '@':
            ch = *++text;
            if (ch >= '0' && ch <= '9') {
                int colour = (15 - (ch - '0')) & 15;

                gTextSettings.colour = colour;
                text++;
                ctx->colour = colour;
                continue;
            }
            break;
        case '\t':
            ctx->margin = x & 0xff;
            text++;
            continue;
        case '\r':
            ctx->margin = 0;
            text++;
            continue;
        default:
            break;
        }
        if (ch >= 0) {
            code = (u8)ch;
            if (ctx->fixed) {
                step = advance >> 1;
            } else {
                step = (widths[code >> 1] >> ((code & 1) * 4)) & 15;
            }
            next = text + 1;
            if (baseX + x + step + rightMargin > ctx->width * 8) {
                NEW_LINE();
            }
        } else {
            code = ((u8)ch << 8) | (u8)text[1];
            step = advance;
            next = text + 2;
            right = baseX + x;
            if (size + right + rightMargin > ctx->width * 8) {
                NEW_LINE();
            } else if (x + size + size + baseX + rightMargin > ctx->width * 8) {
                scan = text;
                SKIP_CHAR(scan);
                if (Text_IsForbiddenLineStart((const u8 *)scan)) {
                    NEW_LINE();
                } else if (code == SJIS_OPEN_PARENTHESIS || code == SJIS_OPEN_CORNER_BRACKET) {
                    NEW_LINE();
                }
            } else if (right + size * 3 + rightMargin > ctx->width * 8) {
                scan = text;
                if (code == SJIS_OPEN_PARENTHESIS || code == SJIS_OPEN_CORNER_BRACKET) {
                    SKIP_CHAR(scan);
                    if (*scan != 0) {
                        SKIP_CHAR(scan);
                        if (Text_IsForbiddenLineStart((const u8 *)scan)) {
                            NEW_LINE();
                        }
                    }
                } else {
                    SKIP_CHAR(scan);
                    if (Text_IsForbiddenLineStart((const u8 *)scan)) {
                        SKIP_CHAR(scan);
                        if (Text_IsForbiddenLineStart((const u8 *)scan)) {
                            NEW_LINE();
                        }
                    }
                }
            } else if (right + size * 4 + rightMargin > ctx->width * 8) {
                scan = text;
                if (code == SJIS_OPEN_PARENTHESIS || code == SJIS_OPEN_CORNER_BRACKET) {
                    SKIP_CHAR(scan);
                    if (*scan != 0) {
                        SKIP_CHAR(scan);
                        if (Text_IsForbiddenLineStart((const u8 *)scan)) {
                            SKIP_CHAR(scan);
                            if (Text_IsForbiddenLineStart((const u8 *)scan)) {
                                NEW_LINE();
                            }
                        }
                    }
                }
            }
        }
    drawGlyph:
        if (y + lineHeight + bottomMargin > ctx->height * 8) {
            ctx->full = 1;
            break;
        }
        draw(ctx, code, tiles, baseX + x, y, size);
        x += step;
        text = next;
        if (oneGlyph) {
            break;
        }
    }
saveCursor:
    ctx->rest = text;
    ctx->x = baseX + x;
    ctx->y = y;
}
