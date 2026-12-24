#include <nitro/gx.h>
#include <nitro/mi.h>

extern int Ov008_Rand(void), ScriptPlayer_Update(void), ScriptPlayer_Draw(void);
extern void Object3d_Update(void), Object3d_Draw(void);
extern int Script_GetSharedValue(int), Script_SetSharedValue(unsigned int, unsigned int);
extern int G2_GetBG2ScrPtr(void), G2_GetBG1ScrPtr(void);
extern void Ov008_RemoveBoughtCopies(void), Ov008_LoadGraphics(void), Ov008_DrawFrame(void);
extern int Ov008_InitPackList(void);
extern void Ov008_LoadPackPicture(int, int), Ov008_DrawPackList(void);
extern int Ov008_UpdatePackList(void);
extern void Ov008_InitCopiesPage(int), Ov008_DrawCopiesPage(void);
extern int Ov008_UpdateCopiesPage(void);
extern void Ov008_InitOpeningPage(void), Ov008_DrawOpeningPage(void);
extern int Ov008_UpdateOpeningPage(void);
extern void Ov008_FinishOpeningPage(void), Ov008_ShowPackInfo(int), Ov008_UpdatePackInfo(int), Ov008_DrawCardText(void);
struct State { unsigned short state, timer; char pad[12]; unsigned short value; char pad2[0x622]; int f634; };
extern struct State gOv008_Shop;
struct Other { char pad[0x10]; int value; };
extern struct Other gOv008_Info;
struct Count { char pad[0x5a]; unsigned short count; };
extern struct Count data_ov008_021b2b60;
int Ov008_UpdatePackShop(void) {
    int done = 0;
    void (*update)(void) = 0;
    int i;
    Ov008_Rand();
    switch (gOv008_Shop.state) {
    case 0:
        gOv008_Shop.timer += 2;
        if (gOv008_Shop.timer == 4) {
            Ov008_ShowPackInfo(1);
            Ov008_LoadGraphics();
            gOv008_Shop.timer = 0;
            gOv008_Shop.state = 1;
        }
        break;
    case 1:
        update = Ov008_DrawPackList;
        if (gOv008_Shop.timer >= 16) gOv008_Shop.state = 2;
        if (gOv008_Shop.timer == 2) {
            *(volatile unsigned int *)0x04000000 = (*(volatile unsigned int *)0x04000000 & ~0x1f00) | 0xf00;
            *(volatile unsigned int *)0x04001000 = (*(volatile unsigned int *)0x04001000 & ~0x1f00) | 0x1c00;
        }
        gOv008_Shop.timer += 2;
        Ov008_UpdatePackInfo(0);
        break;
    case 2:
        switch (Ov008_UpdatePackList()) {
        case 1: gOv008_Shop.state = 3; break;
        case 2: gOv008_Shop.timer = 0; gOv008_Shop.state = 10; Script_SetSharedValue(0, Script_GetSharedValue(0) | 1); break;
        case 3: gOv008_Shop.state = 6; break;
        }
        update = Ov008_DrawPackList;
        break;
    case 3:
        Ov008_InitCopiesPage(0); gOv008_Shop.state = 4; update = Ov008_DrawFrame; break;
    case 4:
        switch (Ov008_UpdateCopiesPage()) {
        case 4: gOv008_Shop.state = 5; break;
        case 5: gOv008_Shop.state = 6; break;
        }
        update = Ov008_DrawCopiesPage; break;
    case 5: gOv008_Shop.state = 2; update = Ov008_DrawFrame; break;
    case 6: Ov008_InitOpeningPage(); Ov008_ShowPackInfo(0); gOv008_Shop.state = 7; update = Ov008_DrawOpeningPage; break;
    case 7: if (Ov008_UpdateOpeningPage() == 1) gOv008_Shop.state = 8; update = Ov008_DrawOpeningPage; break;
    case 8:
        Ov008_FinishOpeningPage(); gOv008_Info.value = gOv008_Shop.value; gOv008_Shop.state = 9; update = Ov008_DrawFrame;
        MIi_CpuClearFast(0, G2_GetBG1ScrPtr(), 0x600); MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x600); Ov008_ShowPackInfo(1); break;
    case 9:
        for (i = 0; i < (data_ov008_021b2b60.count > 6 ? 7 : data_ov008_021b2b60.count); i++) Ov008_LoadPackPicture(i, i);
        Ov008_InitPackList(); Ov008_InitCopiesPage(1); Ov008_RemoveBoughtCopies(); gOv008_Shop.state = 2; update = Ov008_DrawFrame; break;
    case 10:
        update = Ov008_DrawPackList;
        if (gOv008_Shop.timer > 16) { gOv008_Shop.state = 2; done = 1; }
        gOv008_Shop.timer++; break;
    }
    ScriptPlayer_Update(); Object3d_Update(); if (update) update(); Ov008_DrawCardText(); ScriptPlayer_Draw(); Object3d_Draw();
    *(volatile int *)0x04000540 = 1; gOv008_Shop.f634 = 0;
    if (done) { GXx_SetMasterBrightness_((unsigned short *)0x0400006c, -16); GXx_SetMasterBrightness_((unsigned short *)0x0400106c, -16); }
    return done;
}
