/* JPN: list is at 0x0220b358, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

extern char gOv004_PathEditN_3[];
extern char gOv004_PathEdit000n_3[];
#define FRIEND_PICTURES 0x3480

static inline void CopyRow(ListRow *dst, const ListRow *src) {
    dst->kind = src->kind;
    dst->looks = src->looks;
    dst->language = src->language;
    dst->name = src->name;
}

/* One row of the list. Its picture and texts are loaded only when it has changed. */
void Ov004_DrawFriend(int index) {
    int slot = index % LIST_ROWS;
    ConnectScene *scene = &gOv004_Scene;
    ListRow *row;
    u32 kind = gOv004_Scene.list[slot].kind;
    char path[32];
    BackgroundLoad portrait;
    Sprite sprite;

    row = &gOv004_Scene.list[slot];
    if (kind) {
        if (memcmp(&scene->drawn[slot], row, sizeof(ListRow)) != 0) {
            int colour;
            void *file;

            if (kind >= ROW_FIRST_CARD) {
                Text_SetLanguage(row->language);
                Ov004_LoadFriendsText(slot + 1, (char *)row->name.text, 128);
            } else if (kind == ROW_OLD_GAME) {
                Text_SetLanguage(row->oldGame.language);
                Ov004_LoadFriendsText(slot + 1, (char *)row->oldGame.name, 128);
            } else {
                Text_SetLanguage(row->language);
                Ov004_LoadFriendsText(slot + 1, (char *)row->name.text, 128);
            }
            colour = 2;
            if (row->kind == ROW_SELF) {
                colour = 0;
            }
            if (row->kind == ROW_FREE) {
                colour = 1;
            }
            Ov004_DrawFriendPanel(index, colour + 4);
            OS_SPrintf(path, gOv004_PathEditN_3, PORTRAIT(row->looks));
            if (!File_Exists(path)) {
                OS_SPrintf(path, gOv004_PathEdit000n_3);
            }
            file = File_Load(path, 4, 0);
            GraphicsLoad_Init(&portrait);
            portrait.file = file;
            portrait.layer = LAYER_DB_OBJ;
            portrait.tileOffset = slot * PORTRAIT_SIZE + FRIEND_PICTURES;
            portrait.useExtendedPalette = 1;
            portrait.paletteOffset = -1;
            GraphicsLoad_Run(&portrait);
            Task_Invoke(file);
        }
        Text_SetLanguage(gSave.language);
        {
            int y = index * ROW_HEIGHT + 36;
            int picture = slot * PORTRAIT_SIZE + FRIEND_PICTURES;
            int frame;

            sprite.attr01 =
                ATTR01_Y(y - scene->scroll) | ATTR01_PORTRAIT | ATTR01_X(scene->slide + 9);
            sprite.attr2 = (picture / 128) | ATTR2_PALETTE(2) | ATTR2_PRIORITY(2);
            *SpriteList_Add(ENGINE_SUB, 0) = sprite;
            Ov004_DrawFriendsText(scene->slide + 64, y - scene->scroll, slot + 1, 2, 128);
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, scene->slide + 196,
                             index * ROW_HEIGHT + 45 - scene->scroll, 2,
                             (row->kind != ROW_FREE && row->kind != ROW_SELF) + 32);
            Ov004_DrawFriendsText(scene->slide + 64, index * ROW_HEIGHT + 59 - scene->scroll,
                                  (row->kind == ROW_SELF) + 6 + (row->kind == ROW_BUSY) * 2 +
                                  ((row->kind == ROW_STANDBY) ? 1 : 0) * 3, 3, 128);
            if (row->kind != ROW_FREE) {
                frame = 21;
            } else {
                frame = (index == scene->pressedRow) + 12;
            }
            Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, scene->slide + 61,
                             (y = index * ROW_HEIGHT + 53) - scene->scroll, 3, frame);
            if (scene->slide == 0 && scene->isCursorHidden == 0 && index == scene->cursor) {
                Ov004_DrawFriendsCursor(scene->slide + 61, y - scene->scroll, 133, 24);
            }
        }
        CopyRow(&scene->drawn[slot], row);
    } else {
        if (!scene->drawn[slot].kind) {
            return;
        }
        scene->drawn[slot].kind = ROW_EMPTY;
        Ov004_ClearFriendPanel(index);
    }
}
