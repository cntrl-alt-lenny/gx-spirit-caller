#include "../game/ov005_local.h"

/* Rows that the list keeps in memory: those of the window and two more. */
#define ROW_BUFFERS (list->height * 8 / 16 + 2)

/* Sets up a list of one level in the window; getRow gives the text of an item. */
void Ov005_InitTreeList(TreeList *list, Tree *tree, const ScrollBarArea *window, int background,
    int palette, char *(*getRow)(int id, int *icon1, int *icon2)) {
    Fill32(0, &gOv005_TreeList, sizeof(TreeList));
    list->tree = tree;
    list->getRow = getRow;
    list->levels = 1;
    list->unk04 = 0;
    list->unk08 = 0;
    list->window.left = window->left;
    list->window.top = window->top;
    list->window.right = window->right;
    list->window.bottom = window->bottom;
    list->palette = palette;
    list->width = (window->right - window->left + 7) >> 3;
    list->height = ((window->bottom - window->top + 7) >> 3) + 4;
    list->background = background;
    switch (list->background) {
    case 0:
        list->tiles[0] = (char *)Vram_GetSubBg0TileBase() + TILE_SIZE;
        list->map = (int)G2S_GetBG0ScrPtr();
        break;
    case 1:
        list->tiles[0] = (char *)Vram_GetSubBg1TileBase() + TILE_SIZE;
        list->map = (int)G2S_GetBG1ScrPtr();
        break;
    case 2:
        list->tiles[0] = (char *)G2S_GetBG2CharPtr() + TILE_SIZE;
        list->map = (int)G2S_GetBG2ScrPtr();
        break;
    case 3:
        list->tiles[0] = (char *)G2S_GetBG3CharPtr() + TILE_SIZE;
        list->map = (int)G2S_GetBG3ScrPtr();
        break;
    }
    list->page = 0;
    list->rowAreas = Memory_AllocForGroup(ROW_BUFFERS * sizeof(ListRowArea), 4, 0);
    MI_CpuFill8(list->rowAreas, 0, ROW_BUFFERS * sizeof(ListRowArea));
    list->rowIds = Memory_AllocForGroup(ROW_BUFFERS * sizeof(int), 4, 0);
    MI_CpuFill8(list->rowIds, 0, ROW_BUFFERS * sizeof(int));
    list->rows = Memory_AllocForGroup((Ov005_GetTreeItemCount(list->tree) + 1) * sizeof(ListRow), 4, 0);
    Ov005_ReadTreeRows(list);
    Text_InitArea(&gTextState, list->width, list->height);
    Text_SetWidthModeForLanguage(gSave.language);
    Ov005_ClearTreeListPage(list, 0);
    Ov005_ClearTreeListPage(list, 1);
    MIi_CpuClearFast(0, (void *)list->map, MAP_SIZE);
    Palette_MakeGradient(DB_BG_PALETTE(list->palette), 0x7fff, 0);
    Text_SetColours(15, 1);
    list->direction = LIST_STILL;
    list->duration = 0;
    list->timer = 0;
    list->iconSpacing = 14;
}
