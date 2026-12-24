#include <nitro/g2.h>
#include <nitro/mi.h>

typedef struct {
    char _pad0[0x18];
    unsigned int f_18;
    char _pad1[4];
    unsigned int f_20;
} state_02001d98_t;
extern void Text_SetLanguage(int arg);
extern void Text_SetSpaceWidth(state_02001d98_t *p, int v);
extern char *GameText_Get(int id);
extern char *PackText_GetName(int idx);
extern int Text_GetWidthWithSpaces(char *a0, int a1, int a2);
extern void Text_Draw(int a, char *b, int c, int d, int e, int f);
struct Mode { int pad; unsigned chan : 3; };
extern struct Mode gSave;
extern struct { char pad[0x240]; int index; } data_ov006_02255328;
int Ov006_DrawListPackName(char *obj) {
    char *q = G2S_GetBG3CharPtr();
    char *g;
    int width;
    MIi_CpuClearFast(0, q + 0x40, 0x1000);
    Text_SetLanguage(gSave.chan);
    Text_SetSpaceWidth((state_02001d98_t *)(obj + 4), 5);
    if (data_ov006_02255328.index == 0)
        g = GameText_Get(0x1cd);
    else
        g = PackText_GetName(data_ov006_02255328.index);
    width = Text_GetWidthWithSpaces(g, 12, 5);
    if (width >= 168) {
        Text_SetSpaceWidth((state_02001d98_t *)(obj + 4), 4);
        width = Text_GetWidthWithSpaces(g, 12, 4);
    }
    Text_Draw((int)(obj + 4), g, (int)(q + 0x40), 165 - width / 2, 12, 12);
    Text_SetSpaceWidth((state_02001d98_t *)(obj + 4), -1);
    return 1;
}
