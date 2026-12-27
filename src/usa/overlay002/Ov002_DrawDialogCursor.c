#include "game/ov002_dialog.h"
#include <nnsys/g2d.h>

typedef struct { int x, y; } Point;
typedef struct { unsigned attr; unsigned short tile, pad; } Sprite;
extern unsigned int Touch_IsHeld(void);
extern int Ov002_GetDialogTop(Ov002Dialog *dialog);
extern void Ov002_GetDialogButtonCentre(Point *out, Ov002DialogButton *button);
extern void Ov002_GetDialogChoicePosition(Point *out, Ov002Dialog *dialog, int index);
extern void Ov002_LoadDialogCursor(Ov002Dialog *cursor);
extern char data_ov002_022d0eb8[];
extern struct { char pad[0xd0]; int state; } data_ov002_022d0e4c;
extern struct { char pad[0xcf8]; int x; } data_ov002_022d008c;
extern struct { char pad[0x38]; unsigned flags; } gSharedState;

static inline void sprite(Sprite *o, int x, int y, int t) {
    o->attr = ((x & 511) << 16) | ((y & 255) | 0x80000000);
    o->tile = t / 128 | 0xa000;
}

static inline void pos(Point *out, Ov002Dialog *dialog, int i) {
    Point t;

    Ov002_GetDialogChoicePosition(&t, dialog, i);
    *out = t;
}

static inline int active(Ov002DialogButton *b) {
    if (b->active && b->pressTicks) {
        return 1;
    }
    return 0;
}

typedef struct { Point q, p; Sprite o; } CursorParts;

void Ov002_DrawDialogCursor(Ov002Dialog *dialog) {
    CursorParts coords;
    Point centre;
    int frameOrWidth, height;

    if (dialog->fade < DIALOG_TEXT_FADE) {
        return;
    }
    if (dialog->opening) {
        Ov002_LoadDialogCursor(dialog);
    }
    if (data_ov002_022d0e4c.state != 2) {
        return;
    }
    if (dialog->mode == PROMPT_PHASE) {
        int y = Ov002_GetDialogTop((Ov002Dialog *)dialog) + dialog->row * 8;
        int x = data_ov002_022d008c.x * 4 + 4;
        sprite(&coords.o, x * 8, y, 0xb980);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &coords.o, 1);
        if (dialog->selection < 0) {
            return;
        }
        if (Touch_IsHeld() && !dialog->buttons[dialog->selection].highlight) {
            return;
        }
        {
            Ov002DialogButton *button = &dialog->buttons[dialog->selection];
            int enabled = active(button);
            if (enabled) {
                frameOrWidth = !(dialog->buttons[dialog->selection].pressTicks & 4);
            } else {
                frameOrWidth = dialog->buttons[dialog->selection].highlight;
            }
        }
        {
            Point temp;
            Ov002_GetDialogButtonCentre(&temp,
                    (Ov002DialogButton *)&dialog->buttons[dialog->selection]);
            coords.p = temp;
        }
        {
            int y = coords.p.y + Ov002_GetDialogTop((Ov002Dialog *)dialog) - 16;
            int x = coords.p.x - 16;
            int tile = ((frameOrWidth + 1) * 512 + 0xb980) / 128;
            sprite(&coords.o, x, y, (frameOrWidth + 1) * 512 + 0xb980);
        }
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &coords.o, 1);
        return;
    }
    switch (dialog->mode) {
    case PROMPT_TYPE:
    case PROMPT_ATTRIBUTE:
    case PROMPT_DIE:
        if (dialog->invalid) {
            break;
        }
        {
            Point temp;
            Ov002_GetDialogChoicePosition(&temp, dialog, dialog->index);
            coords.q = temp;
        }
        {
            int y = coords.q.y + Ov002_GetDialogTop((Ov002Dialog *)dialog) - 16;
            int x = coords.q.x - 16;
            sprite(&coords.o, x, y, 0xc980);
        }
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &coords.o, 1);
        if (dialog->total) {
            int i;
            for (i = 0; i < 20; i++) {
                if (dialog->mask & (1 << (i + 1))) {
                    break;
                }
            }
            {
                Point temp;
                Ov002_GetDialogChoicePosition(&temp, dialog, i);
                coords.q = temp;
            }
            {
                int y = coords.q.y + Ov002_GetDialogTop((Ov002Dialog *)dialog) - 16;
                int x = coords.q.x - 16;
                coords.o.attr = (coords.o.attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
            }
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &coords.o, 1);
        }
        break;
    case PROMPT_RESULT:
        return;
    }
    if (dialog->mode < 0 && dialog->cursor != 1) {
        return;
    }
    if (dialog->selection < 0) {
        return;
    }
    if (Touch_IsHeld() && !dialog->buttons[dialog->selection].highlight) {
        return;
    }
    frameOrWidth = dialog->mode == PROMPT_POSITION ? 48 : 32;
    height = dialog->mode == PROMPT_POSITION || dialog->mode == PROMPT_PHASE ? 32 : 24;
    {
        Point temp;
        Ov002_GetDialogButtonCentre(&temp,
                (Ov002DialogButton *)&dialog->buttons[dialog->selection]);
        centre = temp;
    }
    {
        int tile = ((!(gSharedState.flags & 16) << 10) + 0xb980) / 128;
        int y = centre.y + Ov002_GetDialogTop((Ov002Dialog *)dialog) - height / 2 - 1;
        int x = centre.x - frameOrWidth / 2 - 1;
        coords.o.attr = ((x & 511) << 16) | ((y & 255) | 0xc0004000);
        coords.o.tile = tile | 0xa000;
    }
    NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &coords.o, 1);
}
