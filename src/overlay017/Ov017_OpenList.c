#include "game/ov017_core.h"

/* Opens a list: collects what the player has of that kind, sets the cursor to what they wear now,
 * draws the rows and shows the background. */
int Ov017_OpenList(ChoiceList *list, int kind) {
    char buffer[NAME_SIZE];
    char level[32];
    BackgroundLoad load;
    u32 titles[2];
    int chosen;
    int count;
    u32 owned;

    MIi_CpuClearFast(0, &gOv017_List, sizeof(gOv017_List));
    list->kind = kind;
    if (kind == CHOOSE_TITLE) {
        int i;

        titles[0] = data_02104f4c.titles[0];
        titles[1] = data_02104f4c.titles[1] & 0xfff;
        list->before = gOv017_Player.title;
        list->count = Ov017_CountBits(titles[0]);
        list->count += Ov017_CountBits(titles[1]);
        chosen = 0;
        count = 0;
        for (i = 0; i < TITLE_BITS; i++) {
            if (titles[i / 32] & (1 << (i % 32))) {
                list->choices[count] = i + 1;
                if (i + 1 == list->before) {
                    chosen = count;
                }
                count++;
            }
        }
        if (chosen >= ROWS) {
            list->top = chosen - (ROWS - 1);
            list->cursor = chosen - list->top;
        } else {
            list->top = 0;
            list->cursor = chosen;
        }
    } else {
        switch (kind) {
        case CHOOSE_CLOTHES: {
            int i;

            list->before = gOv017_Player.clothes;
            owned = (u16)data_02104f4c.clothesAndDisks & 0xfff;
            list->count = Ov017_CountBits(owned);
            chosen = 0;
            count = 0;
            for (i = 0; i < CLOTHES_KINDS; i++) {
                if (owned & (1 << i)) {
                    list->choices[count] = i + 1;
                    if (i + 1 == list->before) {
                        chosen = count;
                    }
                    count++;
                }
            }
            break;
        }
        case CHOOSE_DISK: {
            int i;

            list->before = gOv017_Player.disk;
            owned = (u16)(data_02104f4c.clothesAndDisks >> 16) & 0xff;
            list->count = Ov017_CountBits(owned);
            chosen = 0;
            count = 0;
            for (i = 0; i < DISK_KINDS; i++) {
                if (owned & (1 << i)) {
                    list->choices[count] = i + 1;
                    if (i + 1 == list->before) {
                        chosen = count;
                    }
                    count++;
                }
            }
            break;
        }
        case CHOOSE_SPIRIT: {
            int i;

            list->before = gOv017_Player.spirit;
            owned = data_02104f4c.spirits;
            list->count = Ov017_CountBits(owned);
            chosen = 0;
            count = 0;
            for (i = 0; i < SPIRITS; i++) {
                if (owned & (1 << i)) {
                    list->choices[count] = i + 1;
                    if (i + 1 == list->before) {
                        chosen = count;
                    }
                    count++;
                }
            }
            if (list->before == 0) {
                /* Nothing chosen before: show the first one. */
                gOv017_Player.spirit = list->choices[0];
                gOv017_Player.changed = CHANGED_SPIRIT;
            }
            break;
        }
        }
        if (chosen >= ROWS) {
            list->top = chosen - (ROWS - 1);
            list->cursor = chosen - list->top;
        } else {
            list->top = 0;
            list->cursor = chosen;
        }
    }
    Ov017_SetScrollBar(list);

    if (list->count > ROWS) {
        int i;

        /* One more row above and below the screen. */
        for (i = -1; i < SHOWN_ROWS(list) + 1; i++) {
            if (list->top + i >= 0) {
                if (list->kind != CHOOSE_SPIRIT) {
                    Ov017_DrawSpriteText(
                        (u16)(CHOICES_TILE + ((list->top + 1 + i) % DRAWN_ROWS) * CHOICE_TILES),
                        buffer, Ov017_GetChoiceName(list, list->top + i), NAME_SIZE, TEXT_CENTRE);
                } else {
                    Ov017_DrawSpriteText(
                        (u16)(CHOICES_TILE + ((list->top + 1 + i) % DRAWN_ROWS) * CHOICE_TILES),
                        buffer, Ov017_GetChoiceName(list, list->top + i), SPIRIT_NAME_SIZE,
                        TEXT_LEFT);
                    OS_SPrintf(level, func_0202c0c0(TEXT_LEVEL),
                        data_02104f4c.spiritStates[list->choices[list->top + i] - 1].level + 1);
                    Ov017_DrawSpriteText(
                        (u16)(LEVELS_TILE + ((list->top + 1 + i) % DRAWN_ROWS) * LEVEL_TILES),
                        buffer, level, LEVEL_SIZE, TEXT_LEFT);
                }
            }
        }
    } else {
        int i;

        for (i = 0; i < SHOWN_ROWS(list); i++) {
            if (list->kind != CHOOSE_SPIRIT) {
                Ov017_DrawSpriteText((u16)(CHOICES_TILE + ((i + 1) % DRAWN_ROWS) * CHOICE_TILES),
                    buffer, Ov017_GetChoiceName(list, i), NAME_SIZE, TEXT_CENTRE);
            } else {
                int row = (i + 1) % DRAWN_ROWS;

                Ov017_DrawSpriteText((u16)(CHOICES_TILE + row * CHOICE_TILES), buffer,
                    Ov017_GetChoiceName(list, i), SPIRIT_NAME_SIZE, TEXT_LEFT);
                OS_SPrintf(level, func_0202c0c0(TEXT_LEVEL),
                    data_02104f4c.spiritStates[list->choices[i] - 1].level + 1);
                Ov017_DrawSpriteText((u16)(LEVELS_TILE + row * LEVEL_TILES), buffer, level,
                    LEVEL_SIZE, TEXT_LEFT);
            }
        }
    }
    list->chosen = list->top + list->cursor;

    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(2) | BG_MAP(15);
    func_0201d47c(&load);
    switch (list->kind) {
    case CHOOSE_CLOTHES:
        load.file = func_02006c0c(gOv017_PathHuku, 4, 0);
        break;
    case CHOOSE_DISK:
        load.file = func_02006c0c(gOv017_PathDisck, 4, 0);
        break;
    case CHOOSE_SPIRIT:
        load.file = func_02006c0c(gOv017_PathSeirei, 4, 0);
        break;
    case CHOOSE_TITLE:
        load.file = func_02006c0c(gOv017_PathSyougo, 4, 0);
        break;
    }
    load.layer = LAYER_DB_BG2;
    load.left = 0;
    load.right = 32;
    load.tileOffset = 0x600;
    load.useExtendedPalette = 1;
    load.extendedSlot = 2;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    load.top = 0;
    load.bottom = 16;
    load.useArea = 1;
    load.y = 1;
    func_02093820();
    func_0201e5b8(&load);
    Task_Invoke(load.file);

    /* A bar for each row. */
    func_0201d47c(&load);
    load.file = func_02006c0c(gOv017_PathListBar, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0x880;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    load.left = 0;
    load.right = 27;
    load.extendedSlot = 7;
    load.top = 0;
    load.x = 1;
    load.bottom = 2;
    load.useArea = 1;
    {
        int row;

        for (row = 0; row < SHOWN_ROWS(list); row++) {
            load.y = row * 3 + 2;
            func_0201e5b8(&load);
        }
    }
    Task_Invoke(load.file);
    {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG2);
    }
    return 1;
}
