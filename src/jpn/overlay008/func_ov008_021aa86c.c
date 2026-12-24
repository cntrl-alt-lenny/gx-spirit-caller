extern void MIi_CpuClearFast(int arg0, void *arg1, int arg2);
extern void SpriteList_Create(int arg0);
extern void Touch_Init(void);
extern void Text_LoadHalfWidthFonts(int arg0);
extern void Text_SetLanguage(int arg0);
extern void CardData_SetWork(void *arg0);
extern void CardData_Load(int arg0);
extern void GameText_Load(int arg0);
extern void PackText_SetWork(void *arg0);
extern void PackText_Load(int arg0);
extern int Store_GetClerk(void);
extern void PackShop_PlanDelivery(void);
extern void PackShop_TakeDelivery(void);
extern void Ov008_FindPacksOnSale(void);
extern void Ov008_LoadPacks(void);
extern void Ov008_InitScreens(void);
extern void Ov008_InitInfo(void);
extern void Ov008_InitPackList(void);
extern int Ov008_InitCopiesPage(int arg0);

struct Data040ac {
    char _pad[0x38];
    int f38;
    char _pad2[0xb70 - 0x3c];
    int fb70;
};
extern struct Data040ac gSharedState;

struct Item2780 {
    char _pad0[8];
    int f8;
    char _pad1[0x568 - 0xc];
    int f568;
};
/* The start of the state of this overlay, 0x640 bytes; the rest has names of its own so far. Defined
 * here, because the original loads its address twice below. mwccarm does that only in the file that
 * defines it. */
struct StateStart {
    int unk00[2];
    int f8;
    int unk0c;
} gOv008_Shop = {0};
#define STATE (*(struct Item2780 *)&gOv008_Shop)

extern void *data_ov008_021b2bcc;
extern void *data_ov008_021b2c08;

struct Data104f4c {
    int w0;
    unsigned int chan : 3;
    unsigned int : 29;
    char _pad[0x90c - 8];
    unsigned int _f90cpad : 24;
    unsigned int f90cbit24 : 1;
    unsigned int _f90cpad2 : 7;
};
extern struct Data104f4c gSave;

int Ov008_InitPackShop(void) {
    int i;

    if (gSharedState.fb70 == 0) {
        unsigned short f38;

        MIi_CpuClearFast(0, &gOv008_Shop, 0x640);
        f38 = (unsigned short)gSharedState.f38;
        gOv008_Shop.f8 = (int)f38;
        SpriteList_Create(3);
        Touch_Init();
        Text_LoadHalfWidthFonts(0x24);
        Text_SetLanguage(gSave.chan);
        CardData_SetWork(&data_ov008_021b2bcc);
        CardData_Load(gSave.chan);
        GameText_Load(gSave.chan);
        PackText_SetWork(&data_ov008_021b2c08);
        PackText_Load(gSave.chan);
        if (Store_GetClerk() == 1) {
            STATE.f568 = 1;
        }
        if (gSave.f90cbit24 != 0) {
            unsigned char *p = (unsigned char *)&gSave;

            for (i = 0; i < 0x1a; i++, p += 0x1c) {
                if ((p + 0x1000)[0x56c] != 0 && (p + 0x1000)[0x56d] != 0) {
                    break;
                }
            }
            if (i >= 0x1a) {
                PackShop_PlanDelivery();
                PackShop_TakeDelivery();
            }
        }
        Ov008_FindPacksOnSale();
        Ov008_LoadPacks();
        Ov008_InitScreens();
        Ov008_InitInfo();
        gSharedState.fb70 = gSharedState.fb70 + 1;
        return 0;
    } else {
        Ov008_InitPackList();
        Ov008_InitCopiesPage(1);
        return 1;
    }
}
