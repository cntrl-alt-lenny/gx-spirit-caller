#include <nitro/mi.h>

typedef struct {
    int f0, f4;
    char pad8[0xc];
    int f14;
    char pad18[0xc];
    int f24, f28, f2c;
    char pad30[0x38];
    int f68;
} State;
typedef struct { int f0; unsigned int mode : 3; unsigned int rest : 29; } Config;
extern State gCardText;
extern Config gSave;
extern void Text_SetLanguage(int arg);
extern int Layer_GetMap(int sel);
extern void CardText_DrawName(void);
extern void CardText_StartPage(int a);
extern void func_0202d184(int a);
extern void CardText_DrawData(void);
void CardText_SetCard(int a) {
    if (gCardText.f0 == 0) return;
    gCardText.f24 = a > 0 ? 1 : 0;
    if (a == 1) a = 0;
    if (gCardText.f24 == 0) {
        if (gCardText.f4 != a) {
            MIi_CpuClearFast(0, Layer_GetMap(gCardText.f68), 0xc0);
        }
        gCardText.f4 = a;
        func_0202d184(0);
        return;
    }
    if (gCardText.f4 == a && gCardText.f2c == 0) return;
    Text_SetLanguage(gSave.mode);
    switch (gCardText.f28) {
    case 0:
    default:
        gCardText.f4 = a;
        CardText_DrawName();
        CardText_DrawData();
        CardText_StartPage(0);
        break;
    case 1:
        gCardText.f4 = a;
        CardText_DrawName();
        gCardText.f4 = 0;
        CardText_DrawData();
        CardText_StartPage(0);
        gCardText.f14 = 0;
        gCardText.f4 = a;
        break;
    case 2:
        gCardText.f4 = a;
        CardText_DrawName();
        CardText_DrawData();
        gCardText.f4 = 0;
        CardText_StartPage(0);
        gCardText.f14 = 0;
        gCardText.f4 = a;
        break;
    }
    gCardText.f2c = 0;
}
