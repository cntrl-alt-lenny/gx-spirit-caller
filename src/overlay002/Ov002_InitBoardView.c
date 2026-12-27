#include "game/ov002_markers.h"
#include "game/ov002_banner.h"

extern int GraphicsLoad_Init(Ov002BannerLoad *load);
extern int GraphicsLoad_Run(Ov002BannerLoad *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern void Ov002_LoadHandArrows(void);
extern void Ov002_LoadPileSprites(void);
extern void Ov002_InitHandView(int *hand, int player);
extern void Ov002_InitPileView(Ov002PileView *pile, int player, int area);
extern char data_ov002_022cc218[], data_ov002_022cc230[], data_ov002_022cc248[],
        data_ov002_022cc264[], data_ov002_022cc280[], data_ov002_022cc29c[], data_ov002_022cc2b0[],
        data_ov002_022cc2c8[];
extern u32 data_ov002_022cd73c[];

void Ov002_InitBoardView(Ov002BoardMarkers *self) {
    int i, j;
    Ov002PileView *items;
    char *rows;

    self->previewTicks = 0;
    self->tick = 0;
    self->markCount = 0;
    self->shownCount = 0;
    self->markFade = 0;
    self->linkCount = 0;
    self->linkTimer = 0;
    self->cursor.player = (u16)data_ov002_022cd73c[1];
    self->cursor.area = HAND;
    self->cursor.index = 0;
    self->cursor.visible = 0;
    {
        Ov002BannerLoad load;
        void *file = File_Load(data_ov002_022cc218, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = file;
        load.bg = 9;
        load.offset = 0;
        load.unk10 = 0;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    {
        Ov002BannerLoad load;
        void *file = File_Load(data_ov002_022cc230, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = file;
        load.bg = 9;
        load.enable = 1;
        load.offset = 0x9480;
        load.unk10 = 0x200;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    {
        Ov002BannerLoad load;
        void *file = File_Load(data_ov002_022cc248, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = file;
        load.bg = 9;
        load.enable = 1;
        load.offset = 0xa080;
        load.unk10 = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    {
        Ov002BannerLoad load;
        void *file = File_Load(data_ov002_022cc264, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = file;
        load.bg = 9;
        load.enable = 1;
        load.offset = 0xa480;
        load.unk10 = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    {
        Ov002BannerLoad load;
        void *file = File_Load(data_ov002_022cc280, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = file;
        load.bg = 9;
        load.enable = 1;
        load.offset = 0xb280;
        load.unk10 = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    {
        Ov002BannerLoad load;
        void *file = File_Load(data_ov002_022cc29c, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = file;
        load.bg = 9;
        load.offset = 0x3400;
        load.unk10 = 0x80;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    {
        Ov002BannerLoad load;
        void *file = File_Load(data_ov002_022cc2b0, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = file;
        load.bg = 9;
        load.offset = 0x8980;
        load.unk10 = 0x1a0;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    {
        Ov002BannerLoad load;
        void *file = File_Load(data_ov002_022cc2c8, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = file;
        load.bg = 9;
        load.offset = -1;
        load.unk10 = 0x1c0;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    Ov002_LoadPileSprites();
    Ov002_LoadHandArrows();
    i = 0;
    items = self->entries.piles[0];
    rows = (char *)self->entries.hands;
    for (; i < 2; i++) {
        Ov002PileView *it;
        j = 0;
        it = items;
        for (; j < 4; j++) {
            Ov002_InitPileView(it, i, j + EXTRA_DECK);
            it++;
        }
        Ov002_InitHandView((int *)rows, i);
        items += 4;
        rows += sizeof(Ov002HandView);
    }
}
