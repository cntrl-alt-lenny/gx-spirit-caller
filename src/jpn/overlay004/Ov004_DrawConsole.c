/* JPN: list is at 0x0220b358, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

extern char gOv004_PathChrNTj[], gOv004_PathChrNTe[], gOv004_PathChrHaisin[];
extern char gOv004_PathEditN[], gOv004_PathEdit000n[];

/* One row of the list. Its picture and texts are loaded only when it has changed. */
void Ov004_DrawConsole(int index) {
    int slot = index % LIST_ROWS;
    ConnectScene *scene = &gOv004_Scene;
    ListRow *row = &scene->list[slot];
    u32 kind = row->kind;
    char path[32];
    BackgroundLoad portrait;
    Sprite sprite;
    int y, top, frame;
    void *file;

    if (kind) {
        if (memcmp(&scene->drawn[slot], row, sizeof(ListRow)) != 0) {
            if (kind >= ROW_FIRST_CARD) {
                Text_SetLanguage(row->language);
                Ov004_LoadConsolesText(slot + 1, (char *)row->name.text, 128);
                scene->isRowOldGame[slot] = 0;
            } else if (kind == ROW_OLD_GAME) {
                Text_SetLanguage(row->oldGame.language);
                Ov004_LoadConsolesText(slot + 1, (char *)row->oldGame.name, 128);
                scene->isRowOldGame[slot] = 1;
            } else if (kind == ROW_BUSY) {
                if (scene->isRowOldGame[slot]) {
                    Text_SetLanguage(row->oldGame.language);
                    Ov004_LoadConsolesText(slot + 1, (char *)row->oldGame.name, 128);
                } else {
                    Text_SetLanguage(row->language);
                    Ov004_LoadConsolesText(slot + 1, (char *)row->name.text, 128);
                    scene->isRowOldGame[slot] = 0;
                }
            } else {
                Text_SetLanguage(row->language);
                Ov004_LoadConsolesText(slot + 1, (char *)row->name.text, 128);
                scene->isRowOldGame[slot] = 0;
            }
            frame = 1;
            if (row->kind == ROW_SELF) {
                frame = 0;
            }
            if (scene->isRowOldGame[slot]) {
                frame = 2;
            }
            if (row->kind >= ROW_FIRST_CARD) {
                frame = 3;
            }
            Ov004_DrawConsolePanel(index, frame + 4);
            if (scene->isRowOldGame[slot]) {
                if (row->oldGame.language == LANGUAGE_JAPANESE) {
                    OS_SPrintf(path, gOv004_PathChrNTj);
                } else {
                    OS_SPrintf(path, gOv004_PathChrNTe);
                }
            } else if (row->kind >= ROW_FIRST_CARD) {
                OS_SPrintf(path, gOv004_PathChrHaisin);
            } else {
                OS_SPrintf(path, gOv004_PathEditN, PORTRAIT(row->looks));
                if (File_Exists(path) == 0) {
                    OS_SPrintf(path, gOv004_PathEdit000n);
                }
            }
            file = File_Load(path, 4, 0);
            GraphicsLoad_Init(&portrait);
            portrait.file = file;
            portrait.layer = LAYER_DB_OBJ;
            portrait.tileOffset = slot * PORTRAIT_SIZE + PORTRAIT_PICTURES;
            portrait.useExtendedPalette = 1;
            portrait.paletteOffset = -1;
            GraphicsLoad_Run(&portrait);
            Task_Invoke(file);
        }
        Text_SetLanguage(gSave.language);
        top = index * ROW_HEIGHT;
        y = top + 36;
        sprite.attr01 = ATTR01_Y(y - scene->scroll) | ATTR01_PORTRAIT | ATTR01_X(scene->slide + 9);
        sprite.attr2 = ((slot * PORTRAIT_SIZE + PORTRAIT_PICTURES) / 128) | ATTR2_PALETTE(2) |
                       ATTR2_PRIORITY(2);
        *SpriteList_Add(ENGINE_SUB, 0) = sprite;
        Ov004_DrawConsolesText(scene->slide + 64, y - scene->scroll, slot + 1, 2, 128);
        frame = 26 + (row->kind >= ROW_FIRST_CARD) + ((row->kind == ROW_OLD_GAME) << 1);
        if (scene->isRowOldGame[slot]) {
            frame = 28;
        }
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, scene->slide + 196,
                         top + 45 - scene->scroll, 2, frame);
        y = top + 59;
        Ov004_DrawConsolesText(scene->slide + 64, y - scene->scroll,
                               6 + (row->kind >= ROW_FIRST_CARD) + ((row->kind == ROW_SELF) << 1),
                               3, 128);
        if (scene->slide == 512) {
            frame = 21;
        } else {
            frame = (index == scene->pressedRow) + 12;
        }
        y = top + 53;
        Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, scene->slide + 61, y - scene->scroll, 3,
                         frame);
        if (scene->slide == 0 && scene->isCursorHidden == 0 && index == scene->cursor) {
            Ov004_DrawConsolesCursor(scene->slide + 61, y - scene->scroll, 133, 24);
        }
        scene->drawn[slot].kind = row->kind;
        scene->drawn[slot].looks = row->looks;
        scene->drawn[slot].language = row->language;
        scene->drawn[slot].name = row->name;
    } else {
        if (scene->drawn[slot].kind == ROW_EMPTY) {
            return;
        }
        scene->drawn[slot].kind = ROW_EMPTY;
        Ov004_ClearConsolePanel(index);
    }
}
