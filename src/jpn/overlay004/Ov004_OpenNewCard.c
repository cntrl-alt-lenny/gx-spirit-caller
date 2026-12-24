/* JPN: upperMap is at 0x02210778, 0x260 bytes earlier than in EUR. */
#include "ov004_card.h"

extern char gOv004_PathBgUeMusen_2[], gOv004_PathBgSita1a_2[];

static inline void ShowPlanes(volatile u32 *dispcnt, u32 mask) {
    u32 planes = (*dispcnt & PLANES_MASK) >> 8;

    *dispcnt = (*dispcnt & ~PLANES_MASK) | PLANES(planes | mask);
}

void Ov004_OpenNewCard(void) {
    BackgroundLoad upper;
    BackgroundLoad background;
    void *data;
    volatile u32 *dispcnt;
    u32 planes;

    Ov004_OpenCardView();
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG3OFS = 0;
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(2) | BG_MAP(13);
    GraphicsLoad_Init(&upper);
    upper.file = File_Load(gOv004_PathBgUeMusen_2, 4, 0);
    upper.layer = LAYER_BG3;
    upper.tileOffset = 0x1800;
    upper.extendedSlot = 3;
    data = gOv004_Scene.upperMap;
    upper.map = (int)data;
    upper.useExtendedPalette = 1;
    upper.paletteOffset = 0;
    GraphicsLoad_Run(&upper);
    Task_Invoke(upper.file);
    MIi_CpuCopyFast(data, G2_GetBG3ScrPtr(), 24 * 64);

    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG3OFS = 0;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(6);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr(), 0x40);
    data = File_Load(gOv004_PathBgSita1a_2, 4, 0);
    GraphicsLoad_Init(&background);
    background.file = data;
    background.layer = LAYER_DB_BG3;
    background.tileOffset = 0x40;
    background.map = 0;
    background.useExtendedPalette = 0;
    background.paletteOffset = 8 * PALETTE_SIZE;
    GraphicsLoad_Run(&background);
    Task_Invoke(data);
    ShowPlanes(&REG_DISPCNT, PLANE_BG3);
    dispcnt = &REG_DB_DISPCNT;
    planes = (*dispcnt & PLANES_MASK) >> 8;
    planes &= ~PLANE_BG2;
    *dispcnt = (*dispcnt & ~PLANES_MASK) | PLANES(planes | PLANE_BG3);
    gOv004_Scene.frame = 0;
    Ov004_ShowCard(1);
}
