struct Ov002BoardView;
#include <nitro/g2.h>
#include <nitro/os_format.h>
#include "../game/ov002_duel.h"
#include "../game/scene2d.h"

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)
#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)

extern int gOv002_FieldFileNames[];
extern char gOv002_FieldBg1PathFormat[], gOv002_FieldLayerBPathFormat[],
        gOv002_TimeBasePathFormat[];
extern unsigned char data_ov002_022d008c[];
extern void Task_Invoke(void *block);
extern void func_02094688(const void *source, void *dest, unsigned int size); /* copies */
extern void Ov002_LoadFieldSpellBackground(struct Ov002BoardView *unusedBoard, int fieldIdOrIndex);

/* Loads the two field layers and the time base sprites of the sub engine. The maps are built in
 * `map` and copied to the screen, shifted by two rows with duelLayout bit 1. */
void Ov002_LoadDuelField(void *board) {
    u16 map[0x303];
    GraphicsLoadRequest bg1;
    char bg1Path[0x20];
    GraphicsLoadRequest bg0;
    char bg0Path[0x20];
    char spritePath[0x20];
    GraphicsLoadRequest sprites;
    int fieldName;
    u16 *mapStart;
    int layout;

    void *file;
    u32 planes;
    fieldName = gOv002_FieldFileNames[gSharedState.unkb84 % 49];
    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x1d80;
    GraphicsLoad_Init(&bg1);
    OS_SPrintf(bg1Path, gOv002_FieldBg1PathFormat, fieldName);
    bg1.file = File_Load(bg1Path, 4, 0);
    mapStart = map;
    bg1.layer = LAYER_DB_BG1;
    bg1.map = (int)mapStart;
    bg1.useExtendedPalette = 1;
    bg1.extendedSlot = 1;
    bg1.tileOffset = 0x27c0;
    bg1.paletteOffset = 0xa00;
    GraphicsLoad_Run(&bg1);
    Task_Invoke(bg1.file);
    if (gSave.duelLayout & 2) {
        func_02094688(map + 0x40, G2S_GetBG1ScrPtr(), 0x580);
        func_02094688(mapStart, (char *)G2S_GetBG1ScrPtr() + 0x580, 0x80);
    } else {
        func_02094688(mapStart, G2S_GetBG1ScrPtr(), 0x600);
    }
    REG_DB_BG0OFS = 0;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x1c80;
    G2S_GetBG0ScrPtr();
    GraphicsLoad_Init(&bg0);
    OS_SPrintf(bg0Path, gOv002_FieldLayerBPathFormat, fieldName);
    file = File_Load(bg0Path, 4, 0);
    bg0.layer = LAYER_DB_BG0;
    bg0.map = (int)mapStart;
    bg0.file = file;
    bg0.tileOffset = 0x77c0;
    bg0.useExtendedPalette = 1;
    bg0.extendedSlot = 0;
    bg0.paletteOffset = 0xc00;
    GraphicsLoad_Run(&bg0);
    Task_Invoke(bg0.file);
    map[0x300] = map[0x301] = map[0x302] = 0;
    layout = gSave.duelLayout;
    if (layout & 2) {
        func_02094688(map + ((layout % 2) * 3 + 0x40), G2S_GetBG0ScrPtr(), 0x580);
        layout = gSave.duelLayout;
        func_02094688(map + (layout % 2) * 3, (char *)G2S_GetBG0ScrPtr() + 0x580, 0x80);
    } else {
        func_02094688(map + (layout % 2) * 3, G2S_GetBG0ScrPtr(), 0x600);
    }
    /* DUEL.fieldSpell */
    Ov002_LoadFieldSpellBackground(board, *(int *)(data_ov002_022d008c + 0xdc));
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 3) << 8);
    OS_SPrintf(spritePath, gOv002_TimeBasePathFormat, (int)gSave.duelLayout % 2);
    file = File_Load(spritePath, 4, 0);
    GraphicsLoad_Init(&sprites);
    sprites.file = file;
    sprites.layer = LAYER_DB_OBJ;
    sprites.tileOffset = 0x8780;
    sprites.paletteOffset = 0x180;
    GraphicsLoad_Run(&sprites);
    Task_Invoke(file);
}
