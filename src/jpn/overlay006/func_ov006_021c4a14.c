/* Ov006_DrawRecipeListTitle: text-layout family (Ov006_DrawRecipeMenuDeckName shape) — palette 32,
 * glyph
 * id from a table indexed by obj[22], emit centred at x = 128 - width/2. */
#include <nitro/g2.h>

extern void  Text_InitArea(void *p, int a, int b);
extern void  Text_SetLanguage(int c);
extern void  Text_SetSpaceWidth(void *p, int a);
extern char *GameText_Get(int id);
extern int   Text_GetWidthWithSpaces(char *g, int a, int b);
extern void  Text_Draw(void *p, char *g, void *r, int x, int e, int f);
struct Ov006Mode5 { int pad; unsigned chan : 3; };
extern struct Ov006Mode5 gSave;
extern char data_ov006_021cdd0e[];
int Ov006_DrawRecipeListTitle(int *obj) {
    void *q = G2S_GetBG3CharPtr();
    Text_InitArea((char *)obj + 16, 32, 3);
    Text_SetLanguage(gSave.chan);
    Text_SetSpaceWidth((char *)obj + 16, 5);
    {
        char *g = GameText_Get(*(short *)(data_ov006_021cdd0e + obj[22] * 4));
        Text_Draw((char *)obj + 16, g, (char *)q + 64, 128 - Text_GetWidthWithSpaces(g, 12, 5) / 2, 5, 12);
    }
    Text_SetSpaceWidth((char *)obj + 16, -1);
    return 1;
}
