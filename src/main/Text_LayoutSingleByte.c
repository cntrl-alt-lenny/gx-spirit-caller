#include "game/text.h"

#define CHAR_ELLIPSIS 0x85 /* in Windows-1252 (guess) */

static inline int charWidth(u8 *widths, int ch) {
    return (widths[ch >> 1] >> ((ch & 1) << 2)) & 15;
}

/* Test the whole word before wrapping. A colour change inside it does not
 * introduce a break. The width table stores two four-bit advances per byte. */
void Text_LayoutSingleByte(TextState *ctx, const char *text, char *tiles, int x, int y,
                           int size, DrawGlyph draw) {
    u8 *widths;
    const char *next;
    const char *end;
    int wordWidth;
    const char *scan;
    int cursor;
    int advance;
    int oneGlyph;
    int lineHeight;
    int ch;
    int glyphWidth;
    unsigned rightMargin;
    unsigned bottomMargin;

    if (ctx->delay != TEXT_INSTANT) {
        cursor = ctx->cursor;
    } else {
        cursor = 0;
    }
    oneGlyph = ctx->delay != TEXT_INSTANT;
    advance = ctx->advance;
    if (advance == 0) {
        if (ctx->fixed) {
            advance = size / 2;
        } else {
            advance = 0;
        }
    }
    lineHeight = (u32)ctx->lineHeight ? (u32)ctx->lineHeight : size;
    rightMargin = ctx->marginRight;
    bottomMargin = ctx->marginBottom;
    /* The width table of the font: sizes 8 to 16 in steps of 2. */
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
        wordWidth = 0;
        next = text + 1;
        end = 0;
        if (ch == '\n') {
            cursor = 0;
            y += lineHeight;
            text = next;
            if (!ctx->oneLine) {
                continue;
            }
            break;
        }
        if (ch == ' ') {
            if (cursor > 0) {
                cursor += ctx->useSpaceWidth ? (u32)ctx->space : advance ? advance : size >> 1;
                if (x + cursor + rightMargin > ctx->width * 8) {
                    cursor = 0;
                    y += lineHeight;
                    if (ctx->oneLine) {
                        break;
                    }
                }
            }
            text++;
            continue;
        }
        if (ch == '@') {
            ch = *next;
            text = next;
            if (ch >= '0' && ch <= '9') {
                u32 colour = (15 - (ch - '0')) & 15;

                text = next + 1;
                gTextSettings.colour = colour;
                ctx->colour = colour;
                continue;
            }
        }
        switch (ch) {
        case ',':
        case '-':
        case '.':
        case '/':
        case CHAR_ELLIPSIS:
            end = next;
            break;
        }
        if (end == 0) {
            do {
                switch ((u8)*next) {
                case ',':
                case '-':
                case '.':
                case '/':
                case CHAR_ELLIPSIS:
                    next++;
                    end = next;
                    break;
                case ' ':
                    switch ((u8)next[1]) {
                    case '!':
                    case ':':
                    case ';':
                    case '?':
                        next += 2;
                        break;
                    default:
                        end = next;
                        break;
                    }
                    break;
                case 0:
                case '\n':
                case '(':
                case '@':
                    end = next;
                    break;
                default:
                    next++;
                    break;
                }
            } while (end == 0);
        }
        {
            const char *measure = text;

            while (measure != next) {
                int w;

                if (advance != 0) {
                    w = advance;
                } else {
                    int code = (u8)*measure;

                    w = charWidth(widths, code);
                }
                wordWidth += w;
                measure++;
            }
        }
        if ((u8)*next == '@' && (u8)next[1] >= '0' && (u8)next[1] <= '9') {
            const char *ahead = next + 2;

            while (ahead != 0 && (ch = (u8)*ahead) != 0) {
                switch (ch) {
                case ',':
                case '-':
                case '.':
                case '/':
                case CHAR_ELLIPSIS:
                    wordWidth += advance ? advance : charWidth(widths, ch);
                    ahead = 0;
                    break;
                case ' ':
                    switch ((u8)ahead[1]) {
                    case '!':
                    case ':':
                    case ';':
                    case '?':
                        wordWidth += ctx->useSpaceWidth ? (u32)ctx->space
                                     : advance          ? advance
                                                        : size >> 1;
                        wordWidth += advance ? advance
                                             : charWidth(widths, *(const u8 *)(ahead + 1));
                        ahead += 2;
                        break;
                    default:
                        ahead = 0;
                        break;
                    }
                    break;
                case '@':
                    ahead += 2;
                    break;
                case 0:
                case '\n':
                case '(':
                    ahead = 0;
                    break;
                default:
                    wordWidth += advance ? advance : charWidth(widths, ch);
                    ahead++;
                    break;
                }
            }
        }
        if (x + cursor + wordWidth + rightMargin > ctx->width * 8) {
            if (cursor > 0) {
                cursor = 0;
                y += lineHeight;
                if (ctx->oneLine) {
                    break;
                }
            }
            if (x + cursor + wordWidth + rightMargin > ctx->width * 8) {
                if (y + lineHeight * 2 + bottomMargin > ctx->height * 8) {
                    ctx->full = 1;
                    break;
                }
            }
        }
        if (y + lineHeight + bottomMargin > ctx->height * 8) {
            ctx->full = 1;
            break;
        }
        {
            scan = text;
            while (scan != next) {
                if (advance != 0) {
                    glyphWidth = advance;
                } else {
                    int code = (u8)*scan;

                    glyphWidth = charWidth(widths, code);
                }
                if (x + cursor + glyphWidth + rightMargin > ctx->width * 8) {
                    cursor = 0;
                    y += lineHeight;
                    if (ctx->oneLine) {
                        text = scan;
                        goto saveCursor;
                    }
                }
                draw(ctx, (u8)*scan, tiles, x + cursor, y, size);
                cursor += glyphWidth;
                if (oneGlyph) {
                    text = scan + 1;
                    break;
                }
                scan++;
            }
        }
        if (oneGlyph) {
            break;
        }
        text = end;
    }
saveCursor:
    ctx->rest = text;
    ctx->x = x + cursor;
    ctx->y = y;
}
