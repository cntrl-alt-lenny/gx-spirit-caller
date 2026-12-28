struct Ov002Rewards;
#include "../game/ov002_board.h"
#include "../game/ov002_dialog.h"
#include <nitro/g2.h>
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int x, y; } Point;
typedef struct { u32 attr; u16 tile, pad; } Sprite;
typedef struct { char pad[4]; unsigned lo:3; unsigned b2:2; } Glob;
extern Glob gSave;
extern struct { unsigned short key:13; unsigned short rest:3; u16 pad; } gOv002_DuelCardRecords[];
extern Ov002SmallCardCache gOv002_SmallCardCache;
extern char gOv002_BoardOamManager[];
extern struct { int f0, f4; } gOv002_CardRotationAffines;
extern int Ov002_GetRemainingRitualLevel(void);
extern unsigned short Ov002_GetSecondReplyValue(void);
extern int Ov002_AcquireSmallCardTiles(Ov002SmallCardCache *cache, int cardId);
extern void Ov002_GetDialogButtonCentre(Point *out, Ov002DialogButton *button);
extern void Ov002_DrawDialogButton(Ov002DialogButton *button);
extern void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
extern int Ov002_GetDialogTop(Ov002Dialog *dialog);
extern void Ov002_DrawDialogCursor(Ov002Dialog *dialog);
extern void Ov002_DrawCardListStrip(Ov002Dialog *);
extern void Ov002_DrawDuelResults(struct Ov002Rewards *self);

static inline int active(Ov002DialogButton *p) {
    if (p->active && p->pressTicks) {
        return 1;
    }
    return 0;
}

static inline int frame(Ov002DialogButton *p) {
    int v;

    if (active(p)) {
        v = !(p->pressTicks & 4);
    } else {
        v = p->highlight;
    }
    return v;
}

static inline void pos(Sprite *p, int x, int y) {
    p->attr = (p->attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
}

static inline void tile(Sprite *p, int t) {
    p->tile = (p->tile & ~0x3ff) | t;
}

static inline void set(Sprite *p, int x, int y, int t) {
    pos(p, x, y);
    tile(p, t);
}

static inline u32 pack(int x, int y) {
    u32 mask = 511;

    return (mask & x) | ((mask << 16) & (y << 16));
}

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)

typedef struct { Point p; Sprite sprite; } DialogSprite;

void Ov002_DrawDialog(Ov002Dialog *dialog) {
    DialogSprite coords;
    Sprite sprite;
    int j, i, y, x;

    if (!dialog->active) {
        return;
    }
    Ov002_DrawDialogCursor(dialog);
    switch (dialog->mode) {
    case PROMPT_POSITION:
        if (dialog->fade < DIALOG_TEXT_FADE) {
            break;
        }
        {
            u16 flag = dialog->bits >> 16;
            {
                u32 t = (u32)Ov002_AcquireSmallCardTiles(&gOv002_SmallCardCache,
                        gOv002_DuelCardRecords[(u16)dialog->bits].key) >> 7;
                coords.sprite.attr = 0x80002400;
                coords.sprite.tile = t;
            }
            {
                Point t;
                int enabled;
                Ov002_GetDialogButtonCentre(&t, &dialog->buttons[0]);
                x = t.x;
                y = t.y;
                enabled = active(&dialog->buttons[0]);
                coords.p.x = x;
                coords.p.y = y;
                if (enabled) {
                    j = !(dialog->buttons[0].pressTicks & 4);
                } else {
                    j = dialog->buttons[0].highlight;
                }
            }
            y = coords.p.y + Ov002_GetDialogTop(dialog) - 16;
            y += j;
            j = frame(&dialog->buttons[0]);
            x = coords.p.x - 16 + j;
            pos(&coords.sprite, x, y);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &coords.sprite, 1);
            {
                Point t;
                int y, x, enabled;
                Ov002_GetDialogButtonCentre(&t, &dialog->buttons[1]);
                x = t.x;
                y = t.y;
                enabled = active(&dialog->buttons[1]);
                coords.p.x = x;
                coords.p.y = y;
                if (enabled) {
                    j = !(dialog->buttons[1].pressTicks & 4);
                } else {
                    j = dialog->buttons[1].highlight;
                }
            }
            y = coords.p.y + Ov002_GetDialogTop(dialog) - 17;
            y += j;
            j = frame(&dialog->buttons[1]);
            x = coords.p.x - 16 + j;
            pos(&coords.sprite, x, y);
            coords.sprite.attr = ((u32)gOv002_CardRotationAffines.f4 << 25) | (0x100 |
                    (coords.sprite.attr & 0xc1fffcff));
            if (flag == 0) {
                tile(&coords.sprite, (u32)Ov002_AcquireSmallCardTiles(&gOv002_SmallCardCache, 0) >>
                        7);
            }
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &coords.sprite, 1);
        }
        break;
    case PROMPT_OPTIONS: {
        int i, optionX, spacing;
        if (dialog->fade < DIALOG_TEXT_FADE) {
            break;
        }
        sprite.attr = 0x80006400;
        sprite.tile = 0x1000;
        spacing = dialog->count < 4 ? 64 : 42;
        x = spacing * dialog->index + 32;
        y = Ov002_GetDialogTop(dialog) + (dialog->row << 3);
        set(&sprite, x, y, 0x19b);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        y = Ov002_GetDialogTop(dialog) + (dialog->row << 3);
        pos(&sprite, x + 32, y);
        tile(&sprite, 0x19f);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        for (i = dialog->index + 1; i < dialog->count; i++) {
            optionX = i * spacing + 32;
            y = Ov002_GetDialogTop(dialog) + (dialog->row << 3);
            pos(&sprite, optionX, y);
            tile(&sprite, 0x193);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
            y = Ov002_GetDialogTop(dialog) + (dialog->row << 3);
            pos(&sprite, optionX + 32, y);
            tile(&sprite, 0x197);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        }
        {
            int k, optionX;
            for (k = dialog->index - 1; k >= 0; k--) {
                optionX = k * spacing + 32;
                y = Ov002_GetDialogTop(dialog) + (dialog->row << 3);
                pos(&sprite, optionX, y);
                tile(&sprite, 0x193);
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
                y = Ov002_GetDialogTop(dialog) + (dialog->row << 3);
                pos(&sprite, optionX + 32, y);
                tile(&sprite, 0x197);
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
            }
        }
        break;
    }
    case PROMPT_RESULT:
        Ov002_DrawDuelResults(&dialog->rewards);
        break;
    case PROMPT_HAND:
        if (dialog->fade < DIALOG_TEXT_FADE) {
            break;
        }
        if (dialog->index == Ov002_GetSecondReplyValue()) {
            break;
        }
        dialog->index = Ov002_GetSecondReplyValue();
        Ov002_DrawDialogChoice(dialog, dialog->index);
        break;
    case PROMPT_REMAINING_LEVEL: {
        u32 i;
        j = (int)Ov002_GetRemainingRitualLevel();
        for (i = 0; (u32)i < dialog->bits - j; i++) {
            ((u16 *)G2S_GetBG3ScrPtr() + i)[13] = dialog->ritualTiles[66];
            ((u16 *)G2S_GetBG3ScrPtr() + i)[45] = dialog->ritualTiles[67];
        }
        for (; (u32)i < dialog->bits; i++) {
            ((u16 *)G2S_GetBG3ScrPtr() + i)[13] = dialog->ritualTiles[64];
            ((u16 *)G2S_GetBG3ScrPtr() + i)[45] = dialog->ritualTiles[65];
        }
        break;
    }
    }
    if (dialog->mode < 0) {
        Ov002_DrawCardListStrip(dialog);
    }
    for (i = 0; i < dialog->options; i++) {
        Ov002_DrawDialogButton(&dialog->buttons[i]);
    }
    y = (!(gSave.b2 & 2) << 4) + 0x58 - (dialog->height << 3) / 2;
    if (dialog->mode == PROMPT_RESULT) {
        if (dialog->scroll > 0) {
            dialog->showResultScroll = 1;
        }
        REG_DB_BG2OFS = (((dialog->scroll - 17) << 16) & 0x01ff0000) | 0x1ef;
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, DIALOG_FRAME_LAYER, 63, dialog->fade, 16 -
                dialog->fade);
    } else {
        REG_DB_BG2OFS = ((-y << 16) & 0x01ff0000);
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, DIALOG_LAYERS, 63, dialog->fade, 16 - dialog->fade);
    }
    if (dialog->mode == PROMPT_REMAINING_LEVEL) {
        REG_DB_BG3OFS = pack(((int)gSave.b2 % 2 ? 24 : 0) - 4, -y);
    } else if (dialog->mode == PROMPT_RESULT) {
        REG_DB_BG3OFS = 0;
    } else {
        REG_DB_BG3OFS = (-y << 16) & 0x01ff0000;
    }
    {
        u32 layers = (REG_DB_DISPCNT & 0x1f00) >> 8;
        layers &= ~DIALOG_LAYERS;
        if (dialog->fade < DIALOG_TEXT_FADE) {
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((layers | DIALOG_FRAME_LAYER) << 8);
        } else {
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((layers | DIALOG_LAYERS) << 8);
            dialog->opening = 0;
        }
    }
}
