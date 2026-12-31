/* Draws the rows of the list that can be seen: the texts, cut off with an ellipsis where they do
 * not fit, the places of the icons, and the area of each row that the player can touch.
 *
 * The picture has 256 lines like the map, and the list goes round in it: a row stays where it was
 * drawn until its lines are needed for another one, so a scroll draws only the new rows.
 *
 * C++ like the original: __sinit_ov005_021b1634 constructs gOv005_TreeList and registers its
 * destructor.
 *
 * Differs from Europe: a long text is measured from one pixel further right. Europe measures it from
 * its own place and keeps one pixel free at the right and below, so the cut can fall elsewhere. */
#include <nitro/mi.h>
#include <nitro/std.h>
#include <runtime/string_size.h>

extern "C" {
#include "../game/ov005_local.h"

extern char gOv005_JapaneseEllipsis[];  /* the ellipsis for Japanese */
extern char gOv005_Ellipsis[];  /* and for the other languages */
}

#define TEXT_HEIGHT 14
#define ROW_HEIGHT 16
/* Rows that the list keeps in memory: those of the window and two more. */
#define ROW_BUFFERS (list->height * 8 / ROW_HEIGHT + 2)
#define WINDOW_WIDTH (list->window.right - list->window.left)
#define WINDOW_HEIGHT (list->window.bottom - list->window.top)

/* The control register of a layer. The code reads it, changes one part and puts it together again,
 * so there must have been inline functions like these. */
enum ScreenSize { SCREEN_256x256, SCREEN_512x256, SCREEN_256x512, SCREEN_512x512 };
enum ColorMode { COLOR_16, COLOR_256 };
enum ScreenBase { SCREEN_BASE_0000, SCREEN_BASE_F800 = 31 };
enum CharBase { CHAR_BASE_00000, CHAR_BASE_3C000 = 15 };
enum ExtPalette { EXT_PALETTE_01, EXT_PALETTE_23 };
union BgControl {
    u16 raw;
    struct {
        u16 priority : 2;
        u16 charBase : 4;
        u16 mosaic : 1;
        u16 colorMode : 1;
        u16 screenBase : 5;
        u16 extPalette : 1;
        u16 screenSize : 2;
    };
};

static inline BgControl getSubBg0Control(void) {
    return *(volatile BgControl *)&REG_DB_BG0CNT;
}

static inline BgControl getSubBg1Control(void) {
    return *(volatile BgControl *)&REG_DB_BG1CNT;
}

/* Only here the original also reads the stack copy once more; the named pointer gives that. */
static inline BgControl getSubBg2Control(void) {
    volatile BgControl *control = (volatile BgControl *)&REG_DB_BG2CNT;

    return *control;
}

static inline BgControl getSubBg3Control(void) {
    return *(volatile BgControl *)&REG_DB_BG3CNT;
}

static inline void setSubBg0Control(ScreenSize size, ColorMode color, ScreenBase screen,
    CharBase chars, ExtPalette ext) {
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & BGCNT_KEEP) | (size << 14) | (color << 7)
        | (screen << 8) | (chars << 2) | (ext << 13));
}

static inline void setSubBg1Control(ScreenSize size, ColorMode color, ScreenBase screen,
    CharBase chars, ExtPalette ext) {
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & BGCNT_KEEP) | (size << 14) | (color << 7)
        | (screen << 8) | (chars << 2) | (ext << 13));
}

static inline void setSubBg2Control(ScreenSize size, ColorMode color, ScreenBase screen,
    CharBase chars) {
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & BGCNT_KEEP) | (size << 14) | (color << 7)
        | (screen << 8) | (chars << 2));
}

static inline void setSubBg3Control(ScreenSize size, ColorMode color, ScreenBase screen,
    CharBase chars) {
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & BGCNT_KEEP) | (size << 14) | (color << 7)
        | (screen << 8) | (chars << 2));
}

extern "C" {
char *Text_GetRest(TextState *text);       /* the rest that did not fit, TextState.rest */
/* The first only finds out where a text ends, for Text_GetEndPoint; the second draws it, with a
 * shadow one pixel to the right and below. */
void Text_Measure(TextState *text, char *string, int x, int y, int size);
void Text_DrawWithDropShadow(TextState *text, char *string, char *tiles, int x, int y, int size);
}

void Ov005_DrawTreeList(TreeList *list) {
    int *rowId;
    int left;
    int lineY;
    int y = 0, count = 0;
    ListRowArea *area;
    ListIcon *icon;
    ListRow *row;
    char *ellipsis;
    int ellipsisWidth;

    left = list->window.left & 7;
    rowId = list->rowIds;
    area = list->rowAreas;
    row = list->rows;
    icon = list->icons;
    ellipsis = gSave.language == LANGUAGE_JAPANESE ? gOv005_JapaneseEllipsis
                                                           : gOv005_Ellipsis;
    ellipsisWidth = Text_GetWidth(ellipsis, TEXT_HEIGHT);
    if (list->levels < 1) {
        return;
    }
    Text_InitArea(&gTextState, list->width, 32);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetColours(15, 1);
    MI_CpuFill8(area, 0, ROW_BUFFERS * sizeof(ListRowArea));
    if (list->iconsPerRow) {
        int i;

        for (i = 0; i < list->iconsPerRow * ROW_BUFFERS; i++) {
            list->icons[i].icon = NO_ICON;
        }
    }
    MI_CpuFill8(list->rowIds, 0, ROW_BUFFERS * sizeof(int));

    for (; row->id != 0; row++, y += ROW_HEIGHT) {
        if (y > list->y + WINDOW_HEIGHT) {
            break;
        }
        if (count >= ROW_BUFFERS) {
            break;
        }
        if (y > list->y - ROW_HEIGHT) {
            int textX;
            int x = 0;

            if (list->iconsPerRow) {
                icon->icon = (u16)(row->icons[0] & 0x3fff);
                icon->flags = (row->icons[0] & 0xc000) >> 12;
                icon->x = list->window.left + row->level * 16;
                icon->y = list->window.top + y - list->y + 1;
                icon->unk08 = 0;
                icon++;
                x += list->iconSpacing;
            }
            if (list->iconsPerRow > 1) {
                icon->icon = (u16)(row->icons[1] & 0x3fff);
                icon->flags = (row->icons[1] & 0xc000) >> 12;
                icon->x = list->window.left + x + row->level * 16;
                icon->y = list->window.top + y - list->y + 1;
                icon->unk08 = 0;
                icon++;
                x += list->iconSpacing;
            }
            textX = left + x + row->level * 16;
            lineY = y & 0xff;
            Text_GetWidth(row->text, TEXT_HEIGHT);
            if (row->drawnY < 0) {
                int goesOn = 0;         /* some letters of the next word fit on the line too */
                int length = Strlen(row->text);
                char *text = (char *)Memory_AllocForGroup(length + 4, 4, 0);
                char *rest;
                int endX, endY;

                gTextState.flags |= TEXT_ONE_LINE;
                MI_CpuFill8(text, 0, length + 4);
                STD_CopyString(text, row->text);
                endX = textX + Text_GetWidth(text, TEXT_HEIGHT) + 1;
                if (endX >= WINDOW_WIDTH) {
                    Text_Measure(&gTextState, text, textX + 1, lineY + 1, TEXT_HEIGHT);
                    Text_GetEndPoint(&gTextState, &endX, &endY);
                    rest = Text_GetRest(&gTextState);
                    if (gSave.language == LANGUAGE_JAPANESE) {
                        /* The ellipsis takes the place of the last letters. */
                        *rest = 0;
                        if (rest - text > 3) {
                            if (rest[-2] & 0x80) {
                                STD_CopyString(rest - 2, ellipsis);
                            } else if (rest[-3] & 0x80) {
                                STD_CopyString(rest - 3, ellipsis);
                                *(u16 *)(rest - 1) = 0;
                            } else {
                                STD_CopyString(rest - 2, ellipsis);
                            }
                        }
                    } else {
                        char saved = *rest;

                        *rest = 0;
                        endX += Text_GetWidth(text, TEXT_HEIGHT);
                        *rest = saved;
                        if (endX + ellipsisWidth + 1 < list->width * 8) {
                            goesOn = 1;
                        } else {
                            *rest = 0;
                            /* rest > text without the casts does not match. */
                            do {
                                rest--;
                                if (rest[-1] & 0x80) {
                                    rest--;
                                }
                                *rest = 0;
                            } while (textX + Text_GetWidth(text, TEXT_HEIGHT) + 2 + ellipsisWidth
                                    >= WINDOW_WIDTH
                                && (int)rest > (int)text);
                            STD_CopyString(rest, ellipsis);
                            rest[3] = 0;
                        }
                    }
                }
                Ov005_ClearLinesWrapped(list, list->page, lineY, ROW_HEIGHT);
                Ov005_ForgetDrawnRows(list, lineY, row->id, ROW_HEIGHT);
                Text_DrawWithDropShadow(&gTextState, text, list->tiles[list->page], textX, lineY + 1,
                    TEXT_HEIGHT);
                if (goesOn == 1) {
                    /* Letter by letter, as long as there is room for the ellipsis. */
                    int nextX, nextY;
                    char letter[4];
                    char *next;
                    int bytes;

                    Text_GetEndPoint(&gTextState, &nextX, &nextY);
                    next = Text_GetRest(&gTextState);
                    letter[0] = *next;
                    *next = 0;
                    nextX += Text_GetWidth(text, TEXT_HEIGHT) + 1;
                    *next = letter[0];
                    textX = nextX;
                    while (textX < WINDOW_WIDTH) {
                        letter[0] = *next;
                        bytes = (letter[0] & 0x80) ? 2 : 1;
                        if (bytes != 2) {
                            letter[1] = 0;
                        } else {
                            letter[1] = next[1];
                            letter[2] = 0;
                        }
                        if (textX + Text_GetWidth(letter, TEXT_HEIGHT) + 1
                            >= WINDOW_WIDTH - (ellipsisWidth + 1)) {
                            break;
                        }
                        Text_DrawWithDropShadow(&gTextState, letter, list->tiles[list->page], textX,
                            lineY + 1, TEXT_HEIGHT);
                        Text_GetEndPoint(&gTextState, &nextX, &nextY);
                        next += bytes;
                        if (*next == 0) {
                            break;
                        }
                        textX = nextX;
                    }
                    Text_DrawWithDropShadow(&gTextState, ellipsis, list->tiles[list->page], nextX,
                        lineY + 1, TEXT_HEIGHT);
                }
                row->drawnY = lineY;
                Memory_FreeBlock(text);
            }
            area->id = row->id;
            area->area.left = list->window.left;
            area->area.top = list->window.top + y - list->y;
            area->area.right = list->window.right;
            area->area.bottom = area->area.top + ROW_HEIGHT;
            /* rowIds only has the rows that can be seen completely. */
            if (area->area.top >= list->window.top && area->area.bottom < list->window.bottom) {
                *rowId = row->id;
                rowId++;
            }
            if (area->area.left < list->window.left) {
                area->area.left = list->window.left;
            }
            if (area->area.top < list->window.top) {
                area->area.top = list->window.top;
            }
            if (area->area.right > list->window.right) {
                area->area.right = list->window.right;
            }
            if (area->area.bottom > list->window.bottom) {
                area->area.bottom = list->window.bottom;
            }
            count++;
            area++;
        }
    }

    if (y < list->y + WINDOW_HEIGHT) {
        int below = list->y + WINDOW_HEIGHT - y;

        Ov005_ClearLinesWrapped(list, list->page, y, below + 1);
        Ov005_ForgetDrawnRows(list, y & 0xff, 0, below + 1);
    }
    if (list->twoPages == 1) {
        int step = list->page == 0 ? -1 : 1;

        switch (list->background) {
        case 0: {
            BgControl control = getSubBg0Control();

            setSubBg0Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode,
                (ScreenBase)control.screenBase, (CharBase)(control.charBase + step),
                (ExtPalette)control.extPalette);
            break;
        }
        case 1: {
            BgControl control = getSubBg1Control();

            setSubBg1Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode,
                (ScreenBase)control.screenBase, (CharBase)(control.charBase + step),
                (ExtPalette)control.extPalette);
            break;
        }
        case 2: {
            BgControl control = getSubBg2Control();

            setSubBg2Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode,
                (ScreenBase)control.screenBase, (CharBase)(control.charBase + step));
            break;
        }
        case 3: {
            BgControl control = getSubBg3Control();

            setSubBg3Control((ScreenSize)control.screenSize, (ColorMode)control.colorMode,
                (ScreenBase)control.screenBase, (CharBase)(control.charBase + step));
            break;
        }
        }
        list->page ^= 1;
    }
}
